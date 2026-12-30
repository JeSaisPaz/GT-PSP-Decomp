/* The game's script-bound record natives (runtime/mod/track_records.hpp): the host answers every call, handling
 * a mod track's own board and passing the game's own courses through. The scripts' classes are given these functions
 * by the names gen_func_*; the function table has the originals. As in race_hooks.c, the game image defines the names
 * (which takes the place of the alias file's PROVIDE) and a linked game wraps them (CMakeLists.txt). */
#include "gt_guest_abi.h"

#include <stdint.h>

#ifndef HOOK
#if GT_NATIVE_LINKED_GAME
#define HOOK(name) __wrap_##name
#else
#define HOOK(name) name
#endif
#endif

typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;

/* One value shared by every fake course argument of a getter: a game's own course code, set by the host. */
GT_GUEST_ABI u64 gt_record_fake_value;
GT_GUEST_ABI u64 gt_record_fake_to_long(u32 object)
{
    (void)object;
    return gt_record_fake_value;
}

extern GT_GUEST_ABI void gt_native_record_hook(u32 which, u32 object, u32 self, s32 argc, u32 argv, u32 fake_fn,
                                               u32 fake_value);

static void record_call(u32 which, u32 object, u32 self, s32 argc, u32 argv)
{
    gt_native_record_hook(which, object, self, argc, argv, (u32)(uintptr_t)&gt_record_fake_to_long,
                          (u32)(uintptr_t)&gt_record_fake_value);
}

#define RECORD_GETTER(name, which)                                                                \
    GT_GUEST_ABI void HOOK(name)(u32 *object, u32 self, s32 argc, void *argv)                     \
    {                                                                                             \
        record_call(which, (u32)(uintptr_t)object, self, argc, (u32)(uintptr_t)argv);             \
    }

#define RECORD_MUTATOR(name, which)                                                               \
    GT_GUEST_ABI void HOOK(name)(void *object, u32 self, s32 argc, void *argv)                    \
    {                                                                                             \
        record_call(which, (u32)(uintptr_t)object, self, argc, (u32)(uintptr_t)argv);             \
    }

RECORD_GETTER(gen_func_00002fa0, 0)
RECORD_GETTER(gen_func_0000314c, 1)
RECORD_GETTER(gen_func_0000202c, 2)
RECORD_MUTATOR(gen_func_00002c44, 3)
RECORD_MUTATOR(gen_func_000028b0, 4)
RECORD_MUTATOR(gen_func_00002408, 5)
RECORD_MUTATOR(gen_func_00002558, 6)
RECORD_MUTATOR(gen_func_00002628, 7)
RECORD_MUTATOR(gen_func_00002730, 8)
