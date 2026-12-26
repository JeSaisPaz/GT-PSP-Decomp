// Shared preinit reservation for native test executables (matches gt_native's startup path).
#ifndef GT_ARENA_PREINIT_TEST_H
#define GT_ARENA_PREINIT_TEST_H

#include "gt_arena.h"

#if !defined(__linux__)
#error "tests reserve the guest arena from .preinit_array; this target has no such early hook"
#endif

static void gt_test_arena_preinit(int argc, char **argv, char **envp)
{
    (void)argc;
    (void)argv;
    (void)envp;
    (void)gt_arena_reserve_preinit(64ull << 20);
}

__attribute__((section(".preinit_array"), used))
static void (*const gt_test_arena_preinit_slot)(int, char **, char **) = gt_test_arena_preinit;

#endif
