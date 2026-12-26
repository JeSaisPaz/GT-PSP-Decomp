/* GT PSP EBOOT 0x001a4998 - store word at +0x124 */
#include "c1_core.h"

void core_leaves_001a4998(GtCoreU32_124 *self, u32 value)
{
    self->value = value;
}
