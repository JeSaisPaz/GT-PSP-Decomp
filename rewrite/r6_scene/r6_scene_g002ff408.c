/* GT PSP EBOOT 0x002ff408 - r6_scene_g002ff408 */
#include "r6_scene.h"

typedef struct R6SceneF002ff408_p_a2 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
} R6SceneF002ff408_p_a2;
_Static_assert(__builtin_offsetof(R6SceneF002ff408_p_a2, field_0) == 0, "r6scenef002ff408_p_a2 field_0");
_Static_assert(__builtin_offsetof(R6SceneF002ff408_p_a2, field_4) == 4, "r6scenef002ff408_p_a2 field_4");
_Static_assert(__builtin_offsetof(R6SceneF002ff408_p_a2, field_8) == 8, "r6scenef002ff408_p_a2 field_8");
_Static_assert(sizeof(R6SceneF002ff408_p_a2) >= 12, "r6scenef002ff408_p_a2 size");
typedef struct R6SceneFrameF002ff408 {
    u32 l_20;
    u32 l_1c;
    u32 l_18;
    u32 l_14;
} R6SceneFrameF002ff408;
_Static_assert(__builtin_offsetof(R6SceneFrameF002ff408, l_20) == 0, "r6sceneframef002ff408 l_20");
_Static_assert(__builtin_offsetof(R6SceneFrameF002ff408, l_1c) == 4, "r6sceneframef002ff408 l_1c");
_Static_assert(__builtin_offsetof(R6SceneFrameF002ff408, l_18) == 8, "r6sceneframef002ff408 l_18");
_Static_assert(__builtin_offsetof(R6SceneFrameF002ff408, l_14) == 12, "r6sceneframef002ff408 l_14");
_Static_assert(sizeof(R6SceneFrameF002ff408) >= 16, "r6sceneframef002ff408 size");

extern s32 r6_scene_ext_002ff170(u32 a0, u32 a1, const void *a2, const void *a3);

s32 r6_scene_g002ff408(u32 p_a0, u32 p_a1, R6SceneF002ff408_p_a2 * p_a2, void * p_a3);

s32 r6_scene_g002ff408(u32 p_a0, u32 p_a1, R6SceneF002ff408_p_a2 * p_a2, void * p_a3)
{
    R6SceneFrameF002ff408 frame;
    frame.l_20 = p_a2->field_0;
    frame.l_18 = p_a2->field_8;
    frame.l_1c = p_a2->field_4;
    frame.l_14 = 1065353216;
    return r6_scene_ext_002ff170(p_a0, p_a1, &frame.l_20, p_a3);
}
