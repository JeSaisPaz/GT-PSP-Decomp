/* GT PSP EBOOT 0x0031d2b4 - return the 16-byte entry at 0x564b50 for indexes 0 and 1. */
#include "r6_scene.h"

void *r6_scene_entry_ptr_00564b50(u32 index)
{
    if (index < 2u)
        return &r6_scene_table_00564b50[index * 16u];
    return 0;
}
