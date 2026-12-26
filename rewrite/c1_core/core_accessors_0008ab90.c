/* GT PSP EBOOT 0x0008ab90 - ptr +0x0 word +0x0 */
#include "c1_core.h"

u32 core_accessors_0008ab90(GtCorePtr_0 *self)
{
    const GtCoreU32_0 *inner = (const GtCoreU32_0 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
