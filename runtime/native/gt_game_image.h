/* The compiled game as a file of its own (tools/native/build_game.py): one static ELF image, linked at
 * GT_GAME_IMAGE_BASE, that gt_native --code maps at its addresses on Linux and Windows alike. The ELF entry
 * points at its GtGameImage; the host fills *host before any game code runs. */
#ifndef GT_GAME_IMAGE_H
#define GT_GAME_IMAGE_H

#include "gt_guest_abi.h"
#include "gt_native_fn.h"

#include <stddef.h>
#include <stdint.h>

/* Below 2 GiB, above the arena (up to 1.3 GB) and the uncached aliases at 0x44000000 and 0x48000000. */
#define GT_GAME_IMAGE_BASE 0x60000000u
#define GT_GAME_IMAGE_MAGIC 0x41474d48u /* "HMGA"; changes with either struct */
#define GT_PC_NATIVES 7 /* mod/pc_natives.hpp, in pc::Native's order */

/* Host functions the game calls: gt_native_hle.h, gt_recomp_entry (recomp_bridge_x64.S). */
typedef struct GtGameHost {
    uint64_t (GT_GUEST_ABI *import_call)(uint32_t slot, const uint32_t *regs, uint32_t nregs);
    void (GT_GUEST_ABI *poll)(void);
    void (GT_GUEST_ABI *trap)(const char *symbol);
    uint32_t *(GT_GUEST_ABI *k0)(void);
    uint32_t (GT_GUEST_ABI *sp)(void);
    uint32_t (GT_GUEST_ABI *code_to_guest)(uint32_t code); /* gt_native_fn.h */
    uint32_t (GT_GUEST_ABI *vfpu_dot)(const uint32_t *a, const uint32_t *b); /* rewrite/include/gt_fpu.h */
    void (GT_GUEST_ABI *vfpu_sincos)(uint32_t quarter_turns, uint32_t *sin_out, uint32_t *cos_out);
    uint32_t (GT_GUEST_ABI *vfpu_exp2)(uint32_t x);
    uint32_t (GT_GUEST_ABI *vfpu_rcp)(uint32_t x);
    uint32_t (GT_GUEST_ABI *vfpu_rsq)(uint32_t x);
    uint32_t (GT_GUEST_ABI *vfpu_sqrt)(uint32_t x);
    const void *recomp_entry; /* hybrid runs only */
    /* The PC Options (pc_natives_native.hpp): its natives, the script module that takes them, clear air, the pedals
     * and the mouse. */
    void (GT_GUEST_ABI *pc_native)(uint32_t which, uint32_t out, uint32_t argc, uint32_t argv);
    void (GT_GUEST_ABI *pc_module_created)(uint32_t module);
    float (GT_GUEST_ABI *pc_fog_scale)(void);
    void (GT_GUEST_ABI *pc_race_pad)(uint32_t state);
    void (GT_GUEST_ABI *pc_menu_input)(uint32_t device);
    void (GT_GUEST_ABI *script_fault)(const char *source, uint32_t line, const char *words, const char *name);
    uint32_t (GT_GUEST_ABI *race_hook)(uint32_t point, uint32_t a, uint32_t b, uint32_t c); /* race_hooks.h */
    /* gt_native_garage (gt_native_hle.h). */
    uint32_t (GT_GUEST_ABI *garage)(uint32_t op, const void *collection, const void *in, uint32_t in_size,
                                    const void *vacant, void *out);
    void (GT_GUEST_ABI *script_number)(char *text, uint32_t size, double value, uint32_t single);
    uint32_t (GT_GUEST_ABI *volume_file)(const char *name, uint32_t *file);
    void (GT_GUEST_ABI *menu_key)(void *widget, uint32_t context, uint32_t event);
    uint32_t (GT_GUEST_ABI *script_memory)(void);
    /* The record boards of mods' tracks (mod/track_records.hpp). */
    void (GT_GUEST_ABI *record_hook)(uint32_t which, uint32_t object, uint32_t self, int32_t argc, uint32_t argv,
                                     uint32_t fake_fn, uint32_t fake_value);
} GtGameHost;

typedef struct GtGameImage {
    uint32_t magic;
    uint32_t reserved;
    const GtNativeFnEntry *functions;
    const size_t *function_count;
    GtGameHost *host;
    const void *end;          /* of the image in memory */
    const void *recomp_entry; /* jumps to host->recomp_entry; near enough for a 5-byte jump from game code */
    /* GT_PC_NATIVES functions that call host->pc_native: the game keeps code pointers in 32 bits, so the
     * natives it calls have to be here. */
    void (*const *pc_natives)(uint32_t out, uint32_t argc, uint32_t argv);
    uint32_t *mods_off; /* script_guard.inc, two words: a bit for each mod that is switched off, for the host to set, too */
} GtGameImage;

#endif
