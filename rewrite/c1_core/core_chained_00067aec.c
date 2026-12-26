/* GT PSP EBOOT 0x00067aec - ptr +0x4 word +0x150 */
#include "c1_core.h"

u32 core_chained_00067aec(GtCorePtr_4 *self)
{
    const GtCoreU32_150 *inner = (const GtCoreU32_150 *)GT_LOAD_P(void, self->value);
    return inner->value;
}
