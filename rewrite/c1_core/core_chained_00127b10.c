/* GT PSP EBOOT 0x00127b10 - ptr +0x260 + 0x4 */
#include "c1_core.h"

u8 * core_chained_00127b10(GtCorePtr_260 *self)
{
    return (u8 *)GT_LOAD_P(void, self->value) + 0x4;
}
