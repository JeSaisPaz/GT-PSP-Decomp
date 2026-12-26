// The save list screen's pad handling: what the player's presses end in.
#include "hle/savedata_list.hpp"

#include <cstdio>

#define CHECK(x) do { if (!(x)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

namespace {
using gt::hle::savedata::SaveList;
constexpr std::uint32_t kUp = 0x10u, kDown = 0x40u, kLeft = 0x80u, kCross = 0x4000u, kCircle = 0x2000u;

// Press and release; true when that ends the screen.
bool tap(SaveList &list, std::uint32_t button) { return list.step(button) || list.step(0u); }

SaveList two_saves() {
    SaveList list;
    list.slots = {{.name = "00", .used = true}, {.name = "01", .used = true}, {.name = "02"}};
    list.step(0u);
    return list;
}
}  // namespace

int main() {
    {  // The press that opened the screen does not choose, and the second entry is reachable.
        SaveList list = two_saves();
        list.held = ~0u;
        CHECK(!list.step(kCross) && !list.step(kCross) && !list.step(0u) && !list.decided);
        CHECK(!tap(list, kDown) && list.cursor == 1u);
        CHECK(!list.step(kCross) && list.decided);  // over only once the button is up
        CHECK(list.step(0u) && list.confirmed && list.cursor == 1u);
    }
    {  // The cursor stays inside the list; cancel ends without a choice.
        SaveList list = two_saves();
        CHECK(!tap(list, kUp) && list.cursor == 0u);
        for (int i = 0; i < 5; ++i) tap(list, kDown);
        CHECK(list.cursor == 2u);
        CHECK(tap(list, kCircle) && !list.confirmed);
    }
    {  // Saving over a save asks, No first; No and back return to the list.
        SaveList list = two_saves();
        list.saving = true;
        CHECK(!tap(list, kCross) && list.page == SaveList::Page::Overwrite && !list.yes);
        CHECK(!tap(list, kCross) && list.page == SaveList::Page::List && !list.decided);
        tap(list, kCross);
        tap(list, kLeft);
        CHECK(!tap(list, kCircle) && list.page == SaveList::Page::List);
        tap(list, kCross);
        tap(list, kLeft);
        CHECK(tap(list, kCross) && list.confirmed && list.cursor == 0u);
    }
    {  // A new entry is saved without a question; swapped buttons are honoured.
        SaveList list = two_saves();
        list.saving = true;
        list.accept = kCircle, list.back = kCross;
        tap(list, kDown);
        tap(list, kDown);
        CHECK(tap(list, kCircle) && list.confirmed && list.cursor == 2u);
    }
    {  // No data: either button leaves.
        SaveList list;
        list.page = SaveList::Page::NoData;
        list.step(0u);
        CHECK(tap(list, kCross) && !list.confirmed);
    }
    std::puts("savedata_list_tests: ok");
}
