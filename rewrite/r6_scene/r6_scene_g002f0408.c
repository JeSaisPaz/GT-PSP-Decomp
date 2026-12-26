/* GT PSP EBOOT 0x002f0408 - r6_scene_g002f0408 */
#include "r6_scene.h"

extern void r6_scene_ext_002f03b4(u32 a0, const void *a1);
extern void r6_scene_ext_002f03d0(u32 a0, const void *a1);
extern void r6_scene_ext_002f03ec(u32 a0, const void *a1);

void r6_scene_g002f0408(u32 p_a0, void * p_a1, void * p_a2, void * p_a3);

void r6_scene_g002f0408(u32 p_a0, void * p_a1, void * p_a2, void * p_a3)
{
    r6_scene_ext_002f03b4(p_a0, p_a1);
    r6_scene_ext_002f03d0(p_a0, p_a2);
    r6_scene_ext_002f03ec(p_a0, p_a3);
    return;
}
