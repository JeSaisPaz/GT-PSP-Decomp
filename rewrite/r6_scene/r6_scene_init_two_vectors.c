/* GT PSP EBOOT 0x002cd0f4 - initialise the two 3-float vectors at +0x4c and +0x58. */
#include "r6_scene.h"

typedef struct R6SceneF002cd0f4P0 {
    u8 pad_000[76];
    u8 field_4c;
    u8 pad_04d[11];
    u8 field_58;
} R6SceneF002cd0f4P0;
_Static_assert(sizeof(R6SceneF002cd0f4P0) >= 89, "r6scenef002cd0f4p0 size");
typedef struct R6SceneFrameF002cd0f4 {
    u32 l_30;
    u32 l_2c;
    u32 l_28;
    u32 l_24;
    u32 l_20;
    u32 l_1c;
} R6SceneFrameF002cd0f4;
_Static_assert(sizeof(R6SceneFrameF002cd0f4) >= 24, "r6sceneframef002cd0f4 size");

extern void r6_scene_fn_00347a68(void *a0, void *a1, void *a2);

void r6_scene_init_two_vectors(R6SceneF002cd0f4P0 * p1, void * p2);

void r6_scene_init_two_vectors(R6SceneF002cd0f4P0 * p1, void * p2)
{
    R6SceneFrameF002cd0f4 frame;
    frame.l_28 = 0xbf800000u;
    frame.l_20 = 0x3f800000u;
    frame.l_30 = 0x0u;
    frame.l_2c = 0x0u;
    frame.l_24 = 0x0u;
    frame.l_1c = 0x0u;
    r6_scene_fn_00347a68(p2, &p1->field_4c, &frame.l_30);
    r6_scene_fn_00347a68(p2, &p1->field_58, &frame.l_24);
    return;
}
