/* GT PSP EBOOT 0x000d6dac - store word at +0x40 */
#include "c1_core.h"

void core_leaves_000d6dac(GtCoreU32_40 *self, u32 value)
{
    self->value = value;
}
