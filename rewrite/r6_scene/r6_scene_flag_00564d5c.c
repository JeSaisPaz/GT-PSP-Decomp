/* GT PSP EBOOT 0x00329e00 - test bits 0x0b0000 of the global word. */
#include "r6_scene.h"

u32 r6_scene_flag_00564d5c(void)
{
    return (r6_scene_global_00564d5c & 0xb0000u) != 0;
}
