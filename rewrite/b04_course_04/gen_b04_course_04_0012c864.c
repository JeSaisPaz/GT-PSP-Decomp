/* GT PSP EBOOT 0x0012c864 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012c864(void)
{
  s32 state;
  state = fn_str_s_s_dbt_0012c6dc(0, 0);
  return (u8) (state != 0);
}
