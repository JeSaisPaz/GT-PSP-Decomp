/* GT PSP EBOOT 0x0012d68c - clear word at +0x18 */
#include "c1_core.h"

void core_leaves_0012d68c(GtCoreU32_18 *self)
{
    self->value = 0;
}
