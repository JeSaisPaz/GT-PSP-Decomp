/* GT PSP EBOOT 0x000a02a8 - ptr +0x1e4 float +0x418 */
#include "c1_core.h"

float core_accessors_000a02a8(GtCorePtr_1e4 *self)
{
    const GtCoreF32_418 *inner = (const GtCoreF32_418 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
