/* GT PSP EBOOT 0x003056bc - compare 0x24 bytes of two records. */
#include "r6_scene.h"

extern int r6_scene_fn_memcmp_00332170(const void *a, const void *b, u32 count);

u32 r6_scene_records_match_24(const void *a, const void *b);

u32 r6_scene_records_match_24(const void *a, const void *b)
{
    return r6_scene_fn_memcmp_00332170(a, b, 0x24u) == 0;
}
