/* GT PSP EBOOT 0x001a4990 - store word at +0x64 */
#include "c1_core.h"

void core_leaves_001a4990(GtCoreU32_64 *self, u32 value)
{
    self->value = value;
}
