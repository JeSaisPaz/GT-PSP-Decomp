/* GT PSP EBOOT 0x000b1d30 - clear word at +0x188 */
#include "c1_core.h"

void core_leaves_000b1d30(GtCoreU32_188 *self)
{
    self->value = 0;
}
