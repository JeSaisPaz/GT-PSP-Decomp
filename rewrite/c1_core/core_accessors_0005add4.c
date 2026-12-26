/* GT PSP EBOOT 0x0005add4 - ptr +0x0 word +0x5f4 */
#include "c1_core.h"

u32 core_accessors_0005add4(GtCorePtr_0 *self)
{
    const GtCoreU32_5f4 *inner = (const GtCoreU32_5f4 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
