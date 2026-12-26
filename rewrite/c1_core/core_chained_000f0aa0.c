/* GT PSP EBOOT 0x000f0aa0 - ptr +0x0 + 0x810 */
#include "c1_core.h"

u8 * core_chained_000f0aa0(GtCorePtr_0 *self)
{
    return (u8 *)GT_LOAD_P(void, self->value) + 0x810;
}
