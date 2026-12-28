/* C ABI between the generated HLE shims (tools/native/gen_hle_shims.py -> gt_native_shims.c) and
 * the native host (native_host.cpp). The rewrite calls imports as gen_callee_<stub ELF VA>; each
 * shim packs its arguments into PSP argument registers and calls gt_native_import_call. */
#ifndef GT_NATIVE_HLE_H
#define GT_NATIVE_HLE_H

#include "gt_guest_abi.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GtNativeImport {
    uint32_t nid;
    uint32_t stub_va;    /* ELF VA of the import stub; guest address = GT_GUEST_LOAD_BASE + stub_va */
    const char *library;
    const char *name;    /* trace name (tools/trace/imports.json) */
    uint32_t code_args;  /* bit i: argument register i holds a code address */
} GtNativeImport;

/* Index = HLE import slot = ELF import-stub scan order (generated from tools/native/imports.json). */
extern const GtNativeImport gt_native_imports[];
extern const uint32_t gt_native_import_count;

/* Runs HLE import `slot` with PSP argument registers regs[0..nregs) = a0..t3 (unused registers are
 * passed as 0) and returns v1:v0. On a guest fiber a blocking call parks the calling thread until
 * the HLE scheduler resumes it. */
GT_GUEST_ABI uint64_t gt_native_import_call(uint32_t slot, const uint32_t *regs, uint32_t nregs);

/* GT_POLL() (rewrite/include/gt_types.h) at the back-edge of a loop that waits for state an
 * interrupt, alarm or another thread changes: every 2048 calls on a guest fiber it advances guest
 * time, runs due vblank/alarm/interrupt handlers and may switch threads, like the recompiled build's
 * loop-edge check. */
GT_GUEST_ABI void gt_native_poll(void);

/* Called by the link's trap stubs (tools/native/build_link.py --trap-unresolved) when native code
 * reaches an address without a rewrite: stops the guest with the symbol's name; does not return. */
GT_GUEST_ABI void gt_native_trap(const char *symbol);

/* gt_k0() (rewrite/include/gt_types.h): $k0 of the current guest thread, its kernel context (guest
 * address, set when the HLE creates the thread); NULL without a current thread. */
GT_GUEST_ABI uint32_t *gt_native_k0(void);

/* gt_stack_address() (rewrite/include/gt_types.h): the current guest thread's guest stack pointer. */
GT_GUEST_ABI uint32_t gt_native_sp(void);

/* A mod's function failed and was ended (rewrite/adhoc/script_guard.inc). `source` as script_mods.cpp marked it, `words`
 * says what it did, with %s for `name`. */
GT_GUEST_ABI void gt_native_script_fault(const char *source, uint32_t line, const char *words, const char *name);

/* `value` as JavaScript writes it, into `text` (rewrite/adhoc/script_guard.inc): the game image has no C library. */
GT_GUEST_ABI void gt_native_script_number(char *text, uint32_t size, double value, uint32_t single);

/* The bytes a mod's function may still get (rewrite/adhoc/script_guard.inc): what is free in the PSP's memory and above. */
GT_GUEST_ABI uint32_t gt_native_script_memory(void);

/* A file the volume has beside its table: 1 with its offset in units of 0x40 bytes, stored size, whether it is packed
 * and its size in `file` (rewrite/io/volume_find.c). */
GT_GUEST_ABI uint32_t gt_native_volume_file(const char *name, uint32_t *file);

/* A key goes to the onKeyPress of `widget`: its MRenderContext and event (rewrite/b05_ui_r2_00/fn_str_onkeypress_0016ad94.c). */
GT_GUEST_ABI void gt_native_menu_key(void *widget, uint32_t context, uint32_t event);

/* The cars of mods in a saved garage (rewrite/garage, mod/tables/garage_park.hpp garage_hook). */
GT_GUEST_ABI uint32_t gt_native_garage(uint32_t op, const void *collection, const void *in, uint32_t in_size,
                                       const void *vacant, void *out);

#ifdef __cplusplus
}
#endif

#endif
