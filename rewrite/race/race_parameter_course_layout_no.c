/* GT PSP EBOOT 0x000D0C6C - race_parameter_course_layout_no. */
#include "race.h"

u32 race_parameter_course_layout_no(const RaceParameterHandle *h)
{
    return GT_LOAD_P(RaceParameter, h->data)->course_layout_no;
}
