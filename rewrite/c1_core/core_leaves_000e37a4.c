/* GT PSP EBOOT 0x000e37a4 - store word at +0x10 */
#include "c1_core.h"

void core_leaves_000e37a4(GtCoreU32_10 *self, u32 value)
{
    self->value = value;
}
