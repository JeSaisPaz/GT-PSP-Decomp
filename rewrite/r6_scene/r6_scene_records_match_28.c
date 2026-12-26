/* GT PSP EBOOT 0x003056f8 - compare 0x28 bytes of two records. */
#include "r6_scene.h"

extern int r6_scene_fn_memcmp_00332170(const void *a, const void *b, u32 count);

u32 r6_scene_records_match_28(const void *a, const void *b);

u32 r6_scene_records_match_28(const void *a, const void *b)
{
    return r6_scene_fn_memcmp_00332170(a, b, 0x28u) == 0;
}
