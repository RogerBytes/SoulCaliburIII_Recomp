#include "../bozo/port/sc3_mesh_workers.h"

#include <cassert>
#include <chrono>
#include <functional>
#include <semaphore>
#include <stdexcept>
#include <system_error>

namespace
{
    struct Part : sc3::meshes::MeshJob
    {
        int calls = 0;
        std::function<void()> work;
    };

    void computePart(Part &part, bool atHook)
    {
        assert(!atHook);
        ++part.calls;
        if (part.work)
            part.work();
    }

    std::binary_semaphore resume{0};
    int available = 0;

    struct TestThread
    {
        std::thread thread;

        template <class Run>
        explicit TestThread(Run run)
        {
            if (!available)
                throw std::system_error(std::make_error_code(std::errc::resource_unavailable_try_again));
            --available;
            thread = std::thread(run);
        }
        void join() { thread.join(); }
    };

    struct DelayedThread
    {
        std::thread thread;

        template <class Run>
        explicit DelayedThread(Run run) : thread([run] {
            resume.acquire();
            run();
        }) {}
        void join() { thread.join(); }
    };
}

int main()
{
    using namespace sc3::meshes;
    using Limited = MeshWorkers<Part, TestThread>;
    assert(!Limited::start(0));
    assert(!Limited::start(1));
    available = 1;
    assert(!Limited::start(2));

    auto delayed = MeshWorkers<Part, DelayedThread>::start(1);
    assert(delayed);
    for (int frame = 0; frame < 10; ++frame)
    {
        std::deque<std::shared_ptr<Part>> jobs;
        for (int i = 0; i < 19; ++i)
        {
            jobs.push_back(std::make_shared<Part>());
            delayed->submit(jobs.back());
        }
        const std::weak_ptr<Part> first = jobs.front(), last = jobs.back();
        const auto [made, waited] = delayed->drain(jobs, [](Part &job) { assert(job.calls == 1); });
        assert(made == 19 && waited == 0);
        assert(jobs.empty() && first.expired() && last.expired());
    }
    resume.release();
    delayed.reset();

    using namespace std::chrono_literals;
    std::binary_semaphore entered{0}, release{0}, second{0};
    auto workers = MeshWorkers<Part>::start(2);
    assert(workers);
    std::deque<std::shared_ptr<Part>> jobs;
    auto submit = [&](std::function<void()> work = {}) {
        auto job = std::make_shared<Part>();
        job->work = std::move(work);
        jobs.push_back(job);
        workers->submit(job);
    };
    auto awaitBatch = [&](std::binary_semaphore &started) {
        // A busy queue lock defers the handoff until another submission.
        for (int batch = 0; batch < 50; ++batch)
        {
            for (int i = 0; i < 7; ++i)
                submit();
            if (started.try_acquire_for(100ms))
                return true;
        }
        return false;
    };
    submit([&] {
        entered.release();
        release.acquire();
    });
    if (!awaitBatch(entered))
    {
        release.release();
        return 1;
    }
    submit([&] { second.release(); });
    const bool concurrent = awaitBatch(second);
    submit([&] { release.release(); });
    const size_t total = jobs.size();
    size_t finished = 0;
    workers->drain(jobs, [&](Part &part) {
        assert(&part == jobs[finished].get() && part.calls == 1);
        ++finished;
    });
    assert(concurrent && finished == total);

    for (bool onWorker : {false, true})
    {
        submit([&entered, onWorker] {
            if (onWorker)
                entered.release();
            throw std::runtime_error("vertex failure");
        });
        if (onWorker && !awaitBatch(entered))
            return 1;
        try
        {
            workers->drain(jobs, [](Part &) { assert(false); });
            return 1;
        }
        catch (const std::runtime_error &)
        {
            assert(jobs.empty());
        }
    }
}
