/* GT PSP EBOOT 0x002f52bc - r6_scene_g002f52bc */
#include "r6_scene.h"

typedef struct R6SceneF002f52bc_p_a0 {
    u8 pad_000[192];
    u8 field_c0;
} R6SceneF002f52bc_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002f52bc_p_a0, field_c0) == 192, "r6scenef002f52bc_p_a0 field_c0");
_Static_assert(sizeof(R6SceneF002f52bc_p_a0) >= 193, "r6scenef002f52bc_p_a0 size");
typedef struct R6SceneFrameF002f52bc {
    u32 l_20;
    u32 l_1c;
    u32 l_18;
} R6SceneFrameF002f52bc;
_Static_assert(__builtin_offsetof(R6SceneFrameF002f52bc, l_20) == 0, "r6sceneframef002f52bc l_20");
_Static_assert(__builtin_offsetof(R6SceneFrameF002f52bc, l_1c) == 4, "r6sceneframef002f52bc l_1c");
_Static_assert(__builtin_offsetof(R6SceneFrameF002f52bc, l_18) == 8, "r6sceneframef002f52bc l_18");
_Static_assert(sizeof(R6SceneFrameF002f52bc) >= 12, "r6sceneframef002f52bc size");

extern void r6_scene_ext_0043c904(const void *a0, const void *a1, const void *a2);

void r6_scene_g002f52bc(R6SceneF002f52bc_p_a0 * p_a0);

void r6_scene_g002f52bc(R6SceneF002f52bc_p_a0 * p_a0)
{
    R6SceneFrameF002f52bc frame;
    frame.l_20 = 0;
    frame.l_1c = 0;
    frame.l_18 = 0;
    r6_scene_ext_0043c904(p_a0, &p_a0->field_c0, &frame.l_20);
    return;
}
