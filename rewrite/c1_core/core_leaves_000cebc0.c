/* GT PSP EBOOT 0x000cebc0 - store word at +0x0 */
#include "c1_core.h"

void core_leaves_000cebc0(GtCoreU32_0 *self, u32 value)
{
    self->value = value;
}
