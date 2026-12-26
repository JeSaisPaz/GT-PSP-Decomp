/* GT PSP EBOOT 0x00078900 - ptr +0x4 + 0x3ec */
#include "c1_core.h"

u8 * core_chained_00078900(GtCorePtr_4 *self)
{
    return (u8 *)GT_LOAD_P(void, self->value) + 0x3ec;
}
