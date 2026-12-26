/* GT PSP EBOOT 0x0005adec - ptr +0x0 word +0x5ac */
#include "c1_core.h"

u32 core_accessors_0005adec(GtCorePtr_0 *self)
{
    const GtCoreU32_5ac *inner = (const GtCoreU32_5ac *)GT_LOAD_P(void, self->value);
    return inner->value;
}
