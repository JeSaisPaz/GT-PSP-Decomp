/* Guest-address -> native-function table for the native x64 build (note 65, G2).
 *
 * Guest code addresses are runtime addresses: GT_GUEST_LOAD_BASE + ELF VA (the rewrite names
 * functions by ELF VA, e.g. gen_callee_00476a18 is guest 0x08c7aa18). The rewrite-link track
 * generates one GtNativeFnEntry per function address as
 *     const GtNativeFnEntry gt_native_fn_table[];  const size_t gt_native_fn_table_count;
 * which gt_native (built with GT_NATIVE_REWRITE_LINK=ON) registers before the EBOOT's code-pointer
 * words are relocated. Until then the registry holds only what the boot or a test registers. */
#ifndef GT_NATIVE_FN_H
#define GT_NATIVE_FN_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GT_GUEST_LOAD_BASE 0x08804000u /* psprecomp::kDefaultPspUserLoadBase */
#define GT_GUEST_VA(elf_va) (GT_GUEST_LOAD_BASE + (uint32_t)(elf_va))

typedef struct GtNativeFnEntry {
    uint32_t guest_va;     /* runtime guest address of the function entry */
    const void *native_fn; /* native implementation (non-PIE image, below 4 GiB) */
    /* Result and parameters of the native function, one letter each, for the recompiled-code bridge
     * (recomp_bridge.cpp): v void, b/B s8/u8, h/H s16/u16, i 32-bit integer, p pointer, l 64-bit
     * integer, f float, d double, ? other; variadic words as i; '!' in front: a trap, no
     * rewrite. NULL or "": unknown. */
    const char *sig;
} GtNativeFnEntry;

/* Native function for a guest function entry, or NULL. */
const void *gt_native_fn_for_guest(uint32_t guest_va);
/* Guest entry address of a registered native function, or 0. */
uint32_t gt_guest_for_native_fn(const void *native_fn);
/* Normalises a code address passed to the HLE (thread entries, callbacks, handlers): a registered
 * native function address becomes its guest VA, anything else is returned unchanged. Keeps HLE
 * state and traces in guest addresses. */
uint32_t gt_native_code_to_guest(uint32_t code);

/* Adds entries (any order). Returns 0, or -1 if a guest_va is already mapped to another function
 * (that entry is skipped, the rest are added). */
int gt_native_fn_register(const GtNativeFnEntry *entries, size_t count);
size_t gt_native_fn_count(void);
/* Visits every entry in ascending guest_va order. */
void gt_native_fn_for_each(void (*visit)(const GtNativeFnEntry *entry, void *user), void *user);
void gt_native_fn_clear(void);

#ifdef __cplusplus
}
#endif

#endif
