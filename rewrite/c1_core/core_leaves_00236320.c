/* GT PSP EBOOT 0x00236320 - load float at +0x20 */
#include "c1_core.h"

float core_leaves_00236320(GtCoreF32_20 *self)
{
    return self->value;
}
