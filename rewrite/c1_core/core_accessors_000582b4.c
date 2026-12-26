/* GT PSP EBOOT 0x000582b4 - ptr +0x0 word +0x4 */
#include "c1_core.h"

u32 core_accessors_000582b4(GtCorePtr_0 *self)
{
    const GtCoreU32_4 *inner = (const GtCoreU32_4 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
