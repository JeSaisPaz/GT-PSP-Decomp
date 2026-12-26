/* GT PSP EBOOT 0x00066fa8 - ptr +0x4 + 0x38 */
#include "c1_core.h"

u8 * core_chained_00066fa8(GtCorePtr_4 *self)
{
    return (u8 *)GT_LOAD_P(void, self->value) + 0x38;
}
