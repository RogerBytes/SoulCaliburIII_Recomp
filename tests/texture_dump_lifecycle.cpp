#include "sc3_texture_dump.h"
#include "bozo/render/texture.h"
#include "bozo/render/texture_replace.h"

#include <cassert>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <thread>

namespace bozo::render
{
    uint64_t textureIdentity(const Texture &texture) { return texture.key; }
}

int main()
{
    namespace dump = sc3::texture_dump;
    namespace fs = std::filesystem;
    using namespace std::chrono_literals;
    assert(!dump::on());
    std::ofstream("blocked") << "keep";
    dump::start("blocked");
    assert(!dump::on() && dump::folder().empty());
    fs::create_directory("dump");
    std::ofstream("dump/0000000000000001.png") << "keep";
    std::ofstream("dump/0000000000000002.png.tmp") << "partial";
    std::ofstream("dump/other.png.tmp") << "keep";
    fs::create_directory("dump/0000000000000004.png.tmp");
    dump::start("dump");
    assert(dump::on() && dump::folder() == "dump");
    assert(!fs::exists("dump/0000000000000002.png.tmp") && fs::exists("dump/other.png.tmp"));
    assert(fs::is_directory("dump/0000000000000004.png.tmp"));
    bozo::render::Texture t;
    t.width = t.height = 1;
    t.rgba = {0xffffffff};
    t.asset = true;
    t.key = 1;
    dump::write(t);
    t.key = 2;
    dump::stop();
    dump::write(t);
    dump::start("ignored");
    assert(dump::folder() == "dump");
    t.key = 4;
    dump::write(t);
    t.key = 3;
    dump::write(t);
    dump::write(t);
    dump::stop();
    const auto deadline = std::chrono::steady_clock::now() + 5s;
    while (!dump::written() && std::chrono::steady_clock::now() < deadline)
        std::this_thread::sleep_for(5ms);
    assert(dump::written() == 1 && !dump::on());
    assert(fs::file_size("dump/0000000000000001.png") == 4);
    assert(!fs::exists("dump/0000000000000002.png"));
    assert(fs::file_size("dump/0000000000000003.png") > 8);
    assert(fs::is_directory("dump/0000000000000004.png.tmp"));
    fs::remove("dump/0000000000000004.png.tmp");
    dump::start("dump");
    t.key = 4;
    dump::write(t);
    dump::stop();
    while (dump::written() < 2 && std::chrono::steady_clock::now() < deadline)
        std::this_thread::sleep_for(5ms);
    assert(dump::written() == 2 && fs::file_size("dump/0000000000000004.png") > 8);
}
