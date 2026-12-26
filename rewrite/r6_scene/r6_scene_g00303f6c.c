/* GT PSP EBOOT 0x00303f6c - r6_scene_g00303f6c */
#include "r6_scene.h"

extern void r6_scene_ext_003019d0(const void *a0, const void *a1, const void *a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
extern void r6_scene_ext_00303acc(const void *a0, const void *a1, const void *a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, float a8);

void r6_scene_g00303f6c(void * p_a0, void * p_a1, void * p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12);

void r6_scene_g00303f6c(void * p_a0, void * p_a1, void * p_a2, u32 p_a3, u32 p_t0, u32 p_t1, u32 p_t2, u32 p_t3, float p_f12)
{
    r6_scene_ext_00303acc(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3, p_f12);
    r6_scene_ext_003019d0(p_a0, p_a1, p_a2, p_a3, p_t0, p_t1, p_t2, p_t3);
    return;
}
