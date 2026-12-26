/* GT PSP EBOOT 0x0030e0bc - classify a 32-bit code: 3 for the sentinel, 0 for zero, else 2. */
#include "r6_scene.h"

u32 r6_scene_code_class(u32 code)
{
    if (code == 0x80a00032u)
        return 3;
    if (code == 0u)
        return 0;
    return 2;
}
