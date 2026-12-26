/* GT PSP EBOOT 0x000310e4 - store word at +0x78 */
#include "c1_core.h"

void core_leaves_000310e4(GtCoreU32_78 *self, u32 value)
{
    self->value = value;
}
