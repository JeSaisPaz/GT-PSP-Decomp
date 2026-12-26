/* GT PSP EBOOT 0x00163530 - load float at +0xc8 */
#include "c1_core.h"

float core_leaves_00163530(GtCoreF32_c8 *self)
{
    return self->value;
}
