/* GT PSP EBOOT 0x0016fb8c - store word at +0x18 */
#include "c1_core.h"

void core_leaves_0016fb8c(GtCoreU32_18 *self, u32 value)
{
    self->value = value;
}
