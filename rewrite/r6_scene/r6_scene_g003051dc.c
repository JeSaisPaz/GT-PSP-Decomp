/* GT PSP EBOOT 0x003051dc - r6_scene_g003051dc */
#include "r6_scene.h"

typedef struct R6SceneF003051dc_self {
    s32 field_0;
} R6SceneF003051dc_self;
_Static_assert(__builtin_offsetof(R6SceneF003051dc_self, field_0) == 0, "r6scenef003051dc_self field_0");
_Static_assert(sizeof(R6SceneF003051dc_self) >= 4, "r6scenef003051dc_self size");

extern void r6_scene_ext_00305290(void);
extern void r6_scene_ext_00360654(u32 a0);

void r6_scene_g003051dc(R6SceneF003051dc_self * self);

void r6_scene_g003051dc(R6SceneF003051dc_self * self)
{
    s32 i_1;
    i_1 = self->field_0;
    if ((i_1 == 0)) {
        return;
    }
    r6_scene_ext_00305290();
    r6_scene_ext_00360654(self->field_0);
    return;
}
