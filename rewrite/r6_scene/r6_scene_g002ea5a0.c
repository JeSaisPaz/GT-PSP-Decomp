/* GT PSP EBOOT 0x002ea5a0 - r6_scene_g002ea5a0 */
#include "r6_scene.h"

extern const char r6_scene_xstr_0048e4b4[];
extern s32 r6_scene_ext_00332170(const void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

u32 r6_scene_g002ea5a0(void * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

u32 r6_scene_g002ea5a0(void * p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    (void)p_a1;
    (void)p_a2;
    s32 i_1;
    i_1 = r6_scene_ext_00332170(p_a0, gt_u32_from_ptr(r6_scene_xstr_0048e4b4), 0x6u, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19);
    return (u8) ((i_1 == 0));
}
