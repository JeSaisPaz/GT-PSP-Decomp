// The list screen of sceUtilitySavedata's list modes (LISTLOAD, LISTSAVE), which the PSP firmware draws itself:
// what is on it and what the pad does. savedata.cpp fills and runs it, app/save_list_view.cpp draws it. MIT.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace gt::hle::savedata {

struct SaveSlot {
    std::string name;    // the entry of the game's saveNameList
    bool used = false;   // false: the place a new save goes
    std::string title{};   // SAVEDATA_TITLE
    std::string detail{};  // SAVEDATA_DETAIL, lines
    std::string date{};    // empty for a new save
    std::vector<std::uint8_t> icon{};  // ICON0.PNG
};

struct SaveList {
    enum class Page { List, Overwrite, NoData };

    bool saving = false;
    std::uint32_t language = 1;  // PSP system language: 2 French, 3 Spanish, else English
    std::uint32_t accept = 0x4000u, back = 0x2000u;  // cross and circle, or swapped
    std::vector<SaveSlot> slots;
    std::size_t cursor = 0;
    Page page = Page::List;
    bool yes = false;  // the focused answer of the overwrite question
    bool decided = false, confirmed = false;
    std::uint32_t held = ~0u;  // buttons at the last step: one counts once it has been up

    // One step with the buttons down now. True once the player has decided and let go of every button, so the
    // game does not see the press that closed the screen.
    bool step(std::uint32_t buttons);
};

// Off (the default) keeps the list modes without a screen: scripted and headless runs.
void enable_save_list(bool on);
// The screen that is up, or null.
const SaveList *shown_save_list();

}  // namespace gt::hle::savedata
