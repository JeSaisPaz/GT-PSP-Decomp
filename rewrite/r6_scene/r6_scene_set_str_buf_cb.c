/* GT PSP EBOOT 0x002dc814 - set the string-buffer callback with a zero fourth argument. */
#include "r6_scene.h"

extern void r6_scene_fn_002dc830(u32 a, u32 b, s32 c, u32 d);

void r6_scene_set_str_buf_cb(u32 a, u32 b, s32 c);

void r6_scene_set_str_buf_cb(u32 a, u32 b, s32 c)
{
    r6_scene_fn_002dc830(a, b, c, 0u);
    return;
}
