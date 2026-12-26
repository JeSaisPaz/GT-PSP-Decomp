/* GT PSP EBOOT 0x00213d24 - tail call one of two argument orders based on the first word. */
#include "r4_ui.h"

void r4_tgt_00163380(void *a0, void *a1, void *a2, void *a3);

void r4_choose_tail_00213d24(void *self, void *a1, void *a2, void *a3)
{
    const R4UiSelfPtr00 *obj = self;
    if (GT_LOAD_P(R4UiFlagWord, obj->f_00)->value != 0u)
    {
        r4_tgt_00163380(a1, a3, a2, a3);
        return;
    }
    r4_tgt_00163380(a1, a2, a3, a3);
    return;
}
