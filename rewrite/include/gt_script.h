/* Errors in a mod's script (native build only; rewrite/adhoc/script_guard.inc). The game's VM names an error
 * to a function that does nothing (0x257b7c) and goes on into a null object. The places below end the
 * running call of a mod's function instead; in the game's own scripts, and for psp-gcc, nothing changes. */
#ifndef GT_SCRIPT_H
#define GT_SCRIPT_H

#include "gt_types.h"

#if GT_GUEST_LAYOUT
#define GT_SCRIPT_FAIL(bad, words) 0
#define gt_script_number(text, size, value, single) 0
#else
struct GtScriptGuard;
extern struct GtScriptGuard *gt_script_guards; /* the running calls of mods' functions, or none */

/* An assertion of the game failed. Ends the mod's call that led here and does not return; returns when none did. */
void gt_script_assert(void);

/* For a check of ours in a function that can still answer something harmless: the call ends after the current
 * instruction. 0 when no mod's call led here. */
u32 gt_script_late(const char *words);

/* A number put into a text while a mod's code runs: the shortest digits that read back as the float
 * (`single`) or double, as JavaScript writes numbers, where the game writes eight or sixteen digits after the
 * point. 0, with nothing written, in the game's own scripts. */
int gt_script_number(char *text, u32 size, double value, int single);

/* Bytes a native function may still take. Host fiber stacks fill blocks of 128 KiB (kFiberStackSize,
 * runtime/native/native_host.hpp). */
#define gt_stack_left(local) (gt_u32_from_ptr(local) & 0x1ffffu)

/* Before each instruction of the script thread (a GtAdhocThread) while there are guards. */
void gt_script_step(void *thread);

/* A mod has run. From then on the last reference to an object goes through gt_script_release: lists of thousands
 * of objects that hold each other are released without a native call inside a call for each. */
extern u32 gt_script_mods;
void gt_script_release(void *object);

/* Whether `bad` holds and a mod is to blame for it. */
#define GT_SCRIPT_FAIL(bad, words) (gt_script_guards != 0 && (bad) && gt_script_late(words) != 0)
#endif

#endif
