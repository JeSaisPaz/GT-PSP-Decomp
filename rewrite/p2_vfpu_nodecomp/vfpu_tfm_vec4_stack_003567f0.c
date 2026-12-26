/* GT PSP EBOOT 0x003567f0 - Transform 4D vector by active GU stack matrix (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_tfm_vec4_stack_003567f0(float *out, const float *vec)
{
    u32 index;
    GT_PTR32(const float) m;
    __builtin_memcpy(&index, gen_arru8_00568e00 + 0xff0, 4);
    __builtin_memcpy(&m, gen_arru8_00568e00 + 0xfe0 + index * sizeof(m), sizeof(m));
    gt_vfpu_tfm4(out, GT_LOAD_P(const float, m), vec, 0);
}
