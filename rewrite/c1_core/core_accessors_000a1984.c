/* GT PSP EBOOT 0x000a1984 - ptr +0x0 word +0x4d0 */
#include "c1_core.h"

u32 core_accessors_000a1984(GtCorePtr_0 *self)
{
    const GtCoreU32_4d0 *inner = (const GtCoreU32_4d0 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
