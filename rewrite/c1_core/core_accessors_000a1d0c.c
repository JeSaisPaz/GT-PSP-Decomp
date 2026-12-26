/* GT PSP EBOOT 0x000a1d0c - ptr +0x0 word +0x4c4 */
#include "c1_core.h"

u32 core_accessors_000a1d0c(GtCorePtr_0 *self)
{
    const GtCoreU32_4c4 *inner = (const GtCoreU32_4c4 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
