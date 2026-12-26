/* GT PSP EBOOT 0x00009e40 - clear byte at +0x8 */
#include "c1_core.h"

void core_leaves_00009e40(GtCoreU8_8 *self)
{
    self->value = 0;
}
