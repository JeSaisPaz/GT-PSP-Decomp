/* GT PSP EBOOT 0x00057CA8 - race_operator_get_series_course_code. */
#include "race.h"

u64 race_operator_get_series_course_code(RaceOperatorHandle *h, s32 index)
{
    RaceOperatorCourseCode *code = &GT_LOAD_P(RaceOperatorData, h->data)->series_course_code[index];
    return ((u64)code->high << 32) | (u64)code->low;
}
