/* GT PSP EBOOT 0x00094684 - store word at +0x40 */
#include "c1_core.h"

void core_leaves_00094684(GtCoreU32_40 *self, u32 value)
{
    self->value = value;
}
