/* GT PSP EBOOT 0x0009ff90 - clear word at +0x310 */
#include "c1_core.h"

void core_leaves_0009ff90(GtCoreU32_310 *self)
{
    self->value = 0;
}
