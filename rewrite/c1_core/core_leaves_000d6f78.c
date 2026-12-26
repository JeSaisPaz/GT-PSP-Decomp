/* GT PSP EBOOT 0x000d6f78 - store word at +0x5d4 */
#include "c1_core.h"

void core_leaves_000d6f78(GtCoreU32_5d4 *self, u32 value)
{
    self->value = value;
}
