#include "../bozo/port/sc3_mesh_workers.h"

#include <cassert>
#include <semaphore>
#include <system_error>

namespace
{
    struct Part : sc3::meshes::MeshJob
    {
        int calls = 0;
    };

    void computePart(Part &part, bool atHook)
    {
        assert(!atHook);
        ++part.calls;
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

    auto workers = MeshWorkers<Part>::start(3);
    assert(workers);
    std::deque<std::shared_ptr<Part>> jobs;
    for (int i = 0; i < 200; ++i)
    {
        jobs.push_back(std::make_shared<Part>());
        workers->submit(jobs.back());
    }
    int finished = 0;
    workers->drain(jobs, [&](Part &part) {
        assert(part.calls == 1);
        ++finished;
    });
    assert(finished == 200);
}
