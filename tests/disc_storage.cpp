#include "disc_storage.h"

#include <cassert>
#include <fstream>

int main()
{
    namespace fs = std::filesystem;
    const fs::path selected = "selected.iso", staged = "game/disc.iso";
    fs::create_directory("game");
    std::ofstream(selected) << "disc data";
    assert(discStorage(selected, staged) == DiscStorage::Unknown);
    fs::create_hard_link(selected, staged);
    assert(discStorage(selected, staged) == DiscStorage::Shared);
    assert(discStorage(staged, staged) == DiscStorage::Shared);
    fs::remove(staged);
    fs::copy_file(selected, staged);
    assert(discStorage(selected, staged) == DiscStorage::Separate);
    fs::remove(selected);
    assert(discStorage(selected, staged) == DiscStorage::Unknown);
    assert(discStorage("game", staged) == DiscStorage::Unknown);
}
