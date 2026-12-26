/* GT PSP EBOOT 0x0010719c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010719c(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_003d6bcc(gen_tbl_004d97e8, gen_arru8_004d97f0, 0);
    FUN_003d664c(gen_tbl_004d97e8, gen_arru32_004d97f0, gen_tbl_004d97e8);
    return;
  }
  return;
}
