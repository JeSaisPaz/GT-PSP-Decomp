/* GT PSP EBOOT 0x003567a8 - Transform 3D point (w=1) by active GU stack matrix (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_tfm_point3_stack_003567a8(float *out, const float *point)
{
    u32 index;
    GT_PTR32(const float) m;
    float v[4];
    __builtin_memcpy(&index, gen_arru8_00568e00 + 0xff0, 4);
    __builtin_memcpy(&m, gen_arru8_00568e00 + 0xfe0 + index * sizeof(m), sizeof(m));
    v[0] = point[0];
    v[1] = point[1];
    v[2] = point[2];
    v[3] = 1.0f;
    gt_vfpu_tfm4(out, GT_LOAD_P(const float, m), v, 0);
}
