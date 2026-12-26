/* GT PSP EBOOT 0x00306104 - r6_scene_g00306104 */
#include "r6_scene.h"

extern void r6_scene_ext_00305264(const void *a0);
extern void r6_scene_ext_0030557c(const void *a0, const void *a1);

void r6_scene_g00306104(void * p_a0, void * p_a1);

void r6_scene_g00306104(void * p_a0, void * p_a1)
{
    r6_scene_ext_00305264(p_a0);
    r6_scene_ext_0030557c(p_a0, p_a1);
    return;
}
