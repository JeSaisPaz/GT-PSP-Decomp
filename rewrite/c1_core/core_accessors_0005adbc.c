/* GT PSP EBOOT 0x0005adbc - ptr +0x0 word +0x5f0 */
#include "c1_core.h"

u32 core_accessors_0005adbc(GtCorePtr_0 *self)
{
    const GtCoreU32_5f0 *inner = (const GtCoreU32_5f0 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
