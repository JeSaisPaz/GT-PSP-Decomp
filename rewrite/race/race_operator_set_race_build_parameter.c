/* GT PSP EBOOT 0x00057EE0 - race_operator_set_race_build_parameter. */
#include "race.h"

void race_operator_set_race_build_parameter(RaceOperatorHandle *h, const u32 *source)
{
    u32 *dst;
    s32 i;

    if (source == 0) {
        GT_LOAD_P(RaceOperatorData, h->data)->has_race_build = 0;
        return;
    }
    dst = (u32 *)GT_LOAD_P(void, GT_LOAD_P(RaceOperatorData, h->data)->race_build_parameter);
    for (i = 0; i < 0x22; i++)
        dst[i] = source[i];
    GT_LOAD_P(RaceOperatorData, h->data)->has_race_build = 1;
}
