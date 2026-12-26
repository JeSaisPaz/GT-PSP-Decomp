/* GT PSP EBOOT 0x002300d4 - store word at +0x20 */
#include "c1_core.h"

void core_leaves_002300d4(GtCoreU32_20 *self, u32 value)
{
    self->value = value;
}
