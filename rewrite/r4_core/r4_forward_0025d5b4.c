/* GT PSP EBOOT 0x0025d5b4 - tail call 0x0026e8fc with the member at +60. */
#include "r4_core.h"

u32 r4_tgt_0026e8fc(void *a0, u32 a1, u32 a2, u32 a3);

u32 r4_forward_0025d5b4(void *self, u32 a1, u32 a2, u32 a3)
{
    const R4CoreForward60 *view = self;
    return r4_tgt_0026e8fc(GT_LOAD_P(void, view->member), a1, a2, a3);
}
