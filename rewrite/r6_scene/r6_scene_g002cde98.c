/* GT PSP EBOOT 0x002cde98 - r6_scene_g002cde98 */
#include "r6_scene.h"

typedef struct R6SceneF002cde98_p_a0 {
    u8 pad_000[676];
    u8 field_2a4;
    u8 pad_2a5[15883];
    u8 field_40b0;
} R6SceneF002cde98_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002cde98_p_a0, field_2a4) == 676, "r6scenef002cde98_p_a0 field_2a4");
_Static_assert(__builtin_offsetof(R6SceneF002cde98_p_a0, field_40b0) == 16560, "r6scenef002cde98_p_a0 field_40b0");
_Static_assert(sizeof(R6SceneF002cde98_p_a0) >= 16561, "r6scenef002cde98_p_a0 size");
typedef struct R6SceneF002cde98_p_a1 {
    u8 pad_000[10];
    s16 field_a;
    u8 pad_00c[79];
    u8 field_5b;
} R6SceneF002cde98_p_a1;
_Static_assert(__builtin_offsetof(R6SceneF002cde98_p_a1, field_a) == 10, "r6scenef002cde98_p_a1 field_a");
_Static_assert(__builtin_offsetof(R6SceneF002cde98_p_a1, field_5b) == 91, "r6scenef002cde98_p_a1 field_5b");
_Static_assert(sizeof(R6SceneF002cde98_p_a1) >= 92, "r6scenef002cde98_p_a1 size");

extern void r6_scene_ext_003304e0(const void *a0);
extern void r6_scene_ext_0033057c(const void *a0);
extern void r6_scene_ext_00439bec(const void *a0, const void *a1);

void r6_scene_g002cde98(R6SceneF002cde98_p_a0 * p_a0, R6SceneF002cde98_p_a1 * p_a1);

void r6_scene_g002cde98(R6SceneF002cde98_p_a0 * p_a0, R6SceneF002cde98_p_a1 * p_a1)
{
    p_a1->field_5b = 1;
    if ((p_a1->field_a == 0)) {
        r6_scene_ext_003304e0(&p_a0->field_40b0);
        r6_scene_ext_00439bec(&p_a0->field_2a4, p_a1);
        r6_scene_ext_0033057c(&p_a0->field_40b0);
        return;
    }
    return;
}
