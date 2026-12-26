/* GT PSP EBOOT 0x00067438 - ptr +0x4 + 0x88 */
#include "c1_core.h"

u8 * core_chained_00067438(GtCorePtr_4 *self)
{
    return (u8 *)GT_LOAD_P(void, self->value) + 0x88;
}
