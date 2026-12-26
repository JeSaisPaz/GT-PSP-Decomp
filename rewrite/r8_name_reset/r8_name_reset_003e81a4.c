/* GT PSP EBOOT 0x003e81a4 - r8_name_reset_003e81a4 */
#include "r8_name_reset.h"

u32 r8_name_reset_003e81a4(R8NrString *self)
{
    u8 *text = GT_LOAD_P(u8, self->text);
    u8 *rep = text - 12;
    u32 scratch[4];
    union { GT_PTR32(const R8NrVtbl) vtable; u32 word; } early;
    s32 count;
    GT_STORE_P(self->vtbl , r8_nr_vtbl_004c9990);
    if (rep == r8_nr_empty_00570fd0) {
        GT_STORE_P(early.vtable , r8_nr_vtbl_004c9990);
        return early.word;
    }
    count = r8_nr_count_0035c804(text - 4, -1);
    if (count > 0)
        return (u32)count;
    return r8_nr_free_0038142c(rep, scratch);
}
