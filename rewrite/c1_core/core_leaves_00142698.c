/* GT PSP EBOOT 0x00142698 - clear byte at +0x0 */
#include "c1_core.h"

void core_leaves_00142698(GtCoreU8_0 *self)
{
    self->value = 0;
}
