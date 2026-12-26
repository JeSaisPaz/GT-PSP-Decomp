/* GT PSP EBOOT 0x001519c4 - ptr +0x8 float +0x4fc */
#include "c1_core.h"

float core_accessors_001519c4(GtCorePtr_8 *self)
{
    const GtCoreF32_4fc *inner = (const GtCoreF32_4fc *)GT_LOAD_P(void, self->value);
    return inner->value;
}
