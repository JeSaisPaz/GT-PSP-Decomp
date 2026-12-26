/* GT PSP EBOOT 0x00077ef4 - store word at +0x14 */
#include "c1_core.h"

void core_leaves_00077ef4(GtCoreU32_14 *self, u32 value)
{
    self->value = value;
}
