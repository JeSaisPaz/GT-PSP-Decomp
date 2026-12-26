/* GT PSP EBOOT 0x001601dc - Unpack four bytes to unit floats (vuc2i, vi2f 31) */
#include "p2_vfpu_pack.h"

void vfpu_unpack_bytes_001601dc(float *out, u32 packed)
{
#if defined(__mips__)
    __asm__ volatile(
        "mtv %1, S010.s\n\t"
        "vuc2ifs.s C000.q, S010.s\n\t"
        "vi2f.q C000.q, C000.q, 31\n\t"
        "sv.q C000.q, 0(%0)\n\t"
        : : "r"(out), "r"(packed) : "memory"
    );
#else
    u32 value = packed;
    float scale = gt_fpu_from_bits(0x30000000u); /* 2^-31 */
    int i;

    for (i = 0; i < 4; ++i) {
        u32 lane = ((value & 0xffu) * 0x01010101u) >> 1;
        out[i] = gt_fpu_mul(gt_fpu_cvt_s_w((s32)lane), scale);
        value >>= 8;
    }
#endif
}
