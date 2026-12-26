/* GT PSP EBOOT 0x003e8718 - r8_name_reset_003e8718 */
#include "r8_name_reset.h"

u32 r8_name_reset_003e8718(R8NrString *self)
{
    u8 *text = GT_LOAD_P(u8, self->text);
    u8 *rep = text - 12;
    u32 scratch[4];
    s32 count;
    volatile u32 tail_result;
    GT_STORE_P(self->vtbl , r8_nr_vtbl_004c9990);
    if (rep != r8_nr_empty_00570fd0) {
        count = r8_nr_count_0035c804(text - 4, -1);
        if (count <= 0)
            (void)r8_nr_free_0038142c(rep, scratch);
    }
    tail_result = r8_nr_tail_00360654(self);
    return tail_result;
}
