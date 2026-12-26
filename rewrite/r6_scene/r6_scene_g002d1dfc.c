/* GT PSP EBOOT 0x002d1dfc - r6_scene_g002d1dfc */
#include "r6_scene.h"

typedef struct R6SceneF002d1dfc_p_a0 {
    u8 pad_000[72];
    u8 field_48;
    u8 pad_049[195];
    s8 field_10c;
} R6SceneF002d1dfc_p_a0;
_Static_assert(__builtin_offsetof(R6SceneF002d1dfc_p_a0, field_48) == 72, "r6scenef002d1dfc_p_a0 field_48");
_Static_assert(__builtin_offsetof(R6SceneF002d1dfc_p_a0, field_10c) == 268, "r6scenef002d1dfc_p_a0 field_10c");
_Static_assert(sizeof(R6SceneF002d1dfc_p_a0) >= 269, "r6scenef002d1dfc_p_a0 size");

extern u32 r6_scene_xdata_0053c598;
extern void r6_scene_ext_002d428c(void);
extern void r6_scene_ext_0031b9b4(u32 a0, const void *a1);

void r6_scene_g002d1dfc(R6SceneF002d1dfc_p_a0 * p_a0);

void r6_scene_g002d1dfc(R6SceneF002d1dfc_p_a0 * p_a0)
{
    if ((p_a0->field_10c == '\0')) {
        p_a0->field_10c = 1;
        r6_scene_ext_002d428c();
        r6_scene_ext_0031b9b4(gt_u32_from_ptr(&r6_scene_xdata_0053c598), &p_a0->field_48);
        return;
    }
    return;
}
