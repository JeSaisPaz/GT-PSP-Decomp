/* GT PSP EBOOT 0x00143b98 - ptr +0x8 float +0x778 */
#include "c1_core.h"

float core_accessors_00143b98(GtCorePtr_8 *self)
{
    const GtCoreF32_778 *inner = (const GtCoreF32_778 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
