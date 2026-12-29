// GT native runtime: PSP GE display-list processor (M2 contract).
// MIT licensed; see THIRD_PARTY.md / LICENSE.
//
// The GE runs synchronously: run() executes queued lists until every list is
// finished, the head list waits at its stall address, or the head is paused.
// The HLE layer calls run() after enqueue()/update_stall()/continue_queue().
// sceGeListSync/sceGeDrawSync mode 0 ("wait") cannot block here: they run the
// engine and return 0 when the wait is satisfied, or the current status (> 0,
// STALLING/PAUSED/...) when the calling guest thread has to block and retry.
#pragma once

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>

#include "core/guest.hpp"
#include "ge/backend.hpp"
#include "ge/state.hpp"

namespace gt::ge {

class HdTextures;

// PSP list status values (sceGeListSync / sceGeDrawSync results).
enum GeListStatus : int {
    kGeCompleted = 0,
    kGeQueued = 1,
    kGeDrawing = 2,
    kGeStalling = 3,
    kGePaused = 4,
};

// on_callback kinds.
enum GeCallbackKind : int {
    kGeSignal = 0,
    kGeFinish = 1,
};

// PSP error codes returned by the queue API.
inline constexpr int kGeErrInvalidId = static_cast<int>(0x80000100u);
inline constexpr int kGeErrInvalidPointer = static_cast<int>(0x80000103u);
inline constexpr int kGeErrInvalidSize = static_cast<int>(0x80000104u);
inline constexpr int kGeErrInvalidMode = static_cast<int>(0x80000107u);
inline constexpr int kGeErrBusy = static_cast<int>(0x80000021u);
inline constexpr int kGeErrAlready = static_cast<int>(0x80000020u);
inline constexpr int kGeErrOutOfMemory = static_cast<int>(0x80000022u);
inline constexpr int kGeErrNotPaused = static_cast<int>(0x800001FEu);
inline constexpr int kGeErrInvalidValue = static_cast<int>(0x80000004u);

struct GeStats {
    uint64_t commands = 0;        // words executed (lists + execute())
    uint64_t prims = 0;           // PRIM commands
    uint64_t vertices = 0;        // vertices decoded by PRIM
    uint64_t draws = 0;           // GeBackend::draw calls
    uint64_t clears = 0;          // GeBackend::clear calls
    uint64_t transfers = 0;       // TRXKICK block transfers
    uint64_t clut_loads = 0;      // LOADCLUT
    uint64_t signals = 0;         // SIGNAL+END pairs handled
    uint64_t finishes = 0;        // FINISH+END pairs that completed a list
    uint64_t bbox_tests = 0;
    uint64_t immediate = 0;       // VAP (immediate vertex) triggers, not drawn
    uint64_t patches = 0;         // BEZIER/SPLINE, not implemented
    uint64_t errors = 0;
    std::string last_error;
    std::array<uint32_t, 256> seen{};     // per command
    std::array<uint32_t, 256> unknown{};  // commands with no GE meaning
};

class GeEngine {
public:
    explicit GeEngine(const GuestView& guest);
    ~GeEngine();
    GeEngine(const GeEngine&) = delete;
    GeEngine& operator=(const GeEngine&) = delete;

    // false: execute lists (state, callbacks, block transfers) without drawing. The game does not see the
    // difference unless it reads its framebuffer; what VRAM holds is stale until drawing is on again.
    void set_drawing(bool on);
    void set_backend(GeBackend* backend);
    // Textures of an HD pack in place of the game's (hdtex.hpp), for a backend that takes them; the caller keeps it.
    void set_hd_textures(HdTextures* hd);
    // Every texture is read from the game's memory again, and HD ones loaded again (after HdTextures::replace).
    void forget_textures();
    // What this engine reads is not written for GT_HD_DUMP: another one does that.
    void no_dump();

    // sceGeListEnQueue(Head): returns the list id (0x35000000 ^ slot) or a
    // negative PSP error. `arg` is kept for the HLE layer (the PSP passes the
    // callback argument from the registered callback record, not from here).
    int enqueue(uint32_t list, uint32_t stall, int cbid, uint32_t arg, bool head);
    // sceGeListUpdateStallAddr: 0 or PSP error. Call run() afterwards.
    int update_stall(int id, uint32_t stall);
    int list_sync(int id, int mode);
    int draw_sync(int mode);
    int dequeue(int id);
    int break_queue(int mode);   // sceGeBreak
    int continue_queue();        // sceGeContinue
    void run();

    // Fired during run(): kind kGeSignal / kGeFinish, arg = low 16 bits of
    // the SIGNAL / FINISH data. callback_end_addr() is the address after the
    // END word (the PSP's a2 for SDK > 2.00) while the hook runs.
    std::function<void(int cbid, int kind, uint32_t arg)> on_callback;
    // The car a mark in a list stands for (command 0x11, which the PSP does not have; race_hooks.c). None: a list without
    // marks, and what is drawn of a car is the game's.
    std::function<const CarMark*(uint32_t number)> car_mark;
    uint32_t callback_end_addr() const;
    uint32_t list_arg(int id) const;

    // Executes one command word outside any list (state, PRIM, LOADCLUT,
    // TRXKICK...); list-control commands are ignored. Used by ge_replay.
    void execute(uint32_t word);
    // Ends the current backend render pass (call before presenting).
    void flush();
    // Once per displayed frame: texture cache bookkeeping.
    void next_frame();

    // sceGeSaveContext / sceGeRestoreContext layout (512 words).
    void save_context(uint32_t out[512]) const;
    bool restore_context(const uint32_t in[512]);

    const GeContext& context() const;
    const GeStats& stats() const;

private:
    struct Impl;
    std::unique_ptr<Impl> d_;
};

} // namespace gt::ge
