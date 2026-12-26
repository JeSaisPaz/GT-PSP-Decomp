/* GT PSP EBOOT 0x001259d0 - load float at +0x4 */
#include "c1_core.h"

float core_leaves_001259d0(GtCoreF32_4 *self)
{
    return self->value;
}
