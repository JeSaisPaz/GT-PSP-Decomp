/* GT PSP EBOOT 0x00059478 - store word at +0x28 */
#include "c1_core.h"

void core_leaves_00059478(GtCoreU32_28 *self, u32 value)
{
    self->value = value;
}
