/* GT PSP EBOOT 0x0008ab74 - ptr +0x0 word +0x1d0 */
#include "c1_core.h"

u32 core_accessors_0008ab74(GtCorePtr_0 *self)
{
    const GtCoreU32_1d0 *inner = (const GtCoreU32_1d0 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
