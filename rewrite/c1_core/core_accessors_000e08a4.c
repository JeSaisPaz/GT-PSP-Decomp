/* GT PSP EBOOT 0x000e08a4 - ptr +0x0 word +0x200 */
#include "c1_core.h"

u32 core_accessors_000e08a4(GtCorePtr_0 *self)
{
    const GtCoreU32_200 *inner = (const GtCoreU32_200 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
