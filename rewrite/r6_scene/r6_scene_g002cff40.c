/* GT PSP EBOOT 0x002cff40 - r6_scene_g002cff40 */
#include "r6_scene.h"

extern GT_PTR32(const void) r6_scene_xdata_0053c4d4;
extern const char r6_scene_xstr_004b0a5c[];
extern const char r6_scene_xstr_004b0a50[];
extern void * r6_scene_ext_003197f0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8, float a9, float a10, float a11, float a12, float a13, float a14, float a15);

const void *r6_scene_g002cff40(u32 p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19);

const void *r6_scene_g002cff40(u32 p_a0, u32 p_a1, u32 p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12, float p_f13, float p_f14, float p_f15, float p_f16, float p_f17, float p_f18, float p_f19)
{
    (void)p_a0;
    (void)p_a1;
    if ((GT_LOAD_P(const void, r6_scene_xdata_0053c4d4) == 0)) {
        GT_STORE_P(r6_scene_xdata_0053c4d4, r6_scene_ext_003197f0(gt_u32_from_ptr(r6_scene_xstr_004b0a50), gt_u32_from_ptr(r6_scene_xstr_004b0a5c), p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12, p_f13, p_f14, p_f15, p_f16, p_f17, p_f18, p_f19));
    }
    return GT_LOAD_P(const void, r6_scene_xdata_0053c4d4);
}
