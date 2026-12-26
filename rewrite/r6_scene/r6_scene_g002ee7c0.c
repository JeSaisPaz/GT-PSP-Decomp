/* GT PSP EBOOT 0x002ee7c0 - r6_scene_g002ee7c0 */
#include "r6_scene.h"

extern u32 r6_scene_ext_002ed298(u32 a0);
extern s32 r6_scene_ext_002ee7b4(const void *a0);

u32 r6_scene_g002ee7c0(void * p_a0);

u32 r6_scene_g002ee7c0(void * p_a0)
{
    s32 i_1;
    u32 u_2;
    i_1 = r6_scene_ext_002ee7b4(p_a0);
    if ((i_1 == 0)) {
        return 0;
    }
    u_2 = r6_scene_ext_002ed298(i_1);
    return u_2;
}
