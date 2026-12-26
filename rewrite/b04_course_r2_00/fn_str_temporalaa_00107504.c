/* GT PSP EBOOT 0x00107504 - leaf helper */
#include "b04_course_r2_00.h"
void fn_str_temporalaa_00107504(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_003d6e2c(gen_arru32_004e5f74, gen_str_0049d738);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_003d6eac(gen_arru32_004e5f74);
    return;
  }
  return;
}
