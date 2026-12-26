/* GT PSP EBOOT 0x002eb93c - read the global word 0x53ca40 through its getter. */
#include "r6_scene.h"

extern u32 r6_scene_fn_002e5534(void);

u32 r6_scene_global_0053ca40(void);

u32 r6_scene_global_0053ca40(void)
{
    return r6_scene_fn_002e5534();
}
