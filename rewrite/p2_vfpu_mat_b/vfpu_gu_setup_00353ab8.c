/* GT PSP EBOOT 0x00353ab8 - GU matrix-stack slot command dispatch (VFPU) */
#include "p2_vfpu_mat_b.h"

void vfpu_gu_setup_00353ab8(s32 id, u32 kind, const void *value)
{
    s32 slot = id - 101;

    if (kind >= 14u) {
        return;
    }
    switch (kind) {
    case 0u:
    case 1u:
    case 4u: {
        u32 packed = FUN_00353e68(value);
        u32 command = kind == 0u ? 0x8fu : (kind == 1u ? 0x90u : 0x91u);
        FUN_003537d0(gen_arru8_00568e00, command, slot, packed);
        return;
    }
    case 5u:
#if defined(__mips__)
        __asm__ volatile(
            "lv.s S000.s, 0(%0)\n\t"
            "lv.s S001.s, 4(%0)\n\t"
            "lv.s S002.s, 8(%0)\n\t"
            : : "r"(value) : "memory");
#endif
        vfpu_gu_light_direction_003538e8((void *)gen_arru8_00568e00, slot, value);
        return;
    case 6u:
    case 7u:
    case 8u:
    case 9u:
    case 10u: {
        float angle;
        __builtin_memcpy(&angle, value, 4);
        FUN_00353968(angle, slot, kind);
        return;
    }
    case 13u:
#if defined(__mips__)
        __asm__ volatile(
            "lv.s S000.s, 0(%0)\n\t"
            "lv.s S001.s, 4(%0)\n\t"
            "lv.s S002.s, 8(%0)\n\t"
            "lv.s S003.s, 12(%0)\n\t"
            : : "r"(value) : "memory");
#endif
        vfpu_gu_light_position_00353860((void *)gen_arru8_00568e00, slot, value);
        return;
    default:
        return;
    }
}
