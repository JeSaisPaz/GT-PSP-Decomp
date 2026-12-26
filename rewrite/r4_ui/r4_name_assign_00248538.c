/* GT PSP EBOOT 0x00248538 - build a temporary name and assign it to the holder. */
#include "r4_ui.h"

u32 r4_tgt_003167a4(void *self, void *a1, void *a2, void *a3);
void r4_tgt_00281b1c(void *slot, u32 value, void *a2, void *a3);
u32 r4_tgt_00257ad8(void *target, u32 value, void *a2, void *a3);
u32 r4_tgt_002579ec(void *slot, void *a1, void *a2, void *a3);

void r4_name_assign_00248538(void *self, void *a1, void *a2, void *a3)
{
    u32 tmp = 0u;
    u32 value = r4_tgt_003167a4(self, a1, a2, a3);
    (void)r4_tgt_00281b1c(&tmp, value, a2, a3);
    if (self != (void *)&tmp)
        (void)r4_tgt_00257ad8(self, tmp, a2, a3);
    (void)r4_tgt_002579ec(&tmp, a1, a2, a3);
}
