/* GT PSP EBOOT 0x0005b07c - ptr +0x0 float +0x3fc0 */
#include "c1_core.h"

float core_accessors_0005b07c(GtCorePtr_0 *self)
{
    const GtCoreF32_3fc0 *inner = (const GtCoreF32_3fc0 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
