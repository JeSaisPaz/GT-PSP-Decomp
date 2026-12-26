/* GT PSP EBOOT 0x000D0C78 - race_parameter_set_course_layout_no. */
#include "race.h"

void race_parameter_set_course_layout_no(RaceParameterHandle *h, u32 value)
{
    GT_LOAD_P(RaceParameter, h->data)->course_layout_no = (u8)(value & 0xFFu);
}
