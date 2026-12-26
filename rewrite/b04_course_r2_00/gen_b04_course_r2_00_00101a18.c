/* GT PSP EBOOT 0x00101a18 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00101a18(Arg0Object_664ca3 *value)
{
  FUN_003ced48(value->u32_4);
  FUN_003ced48(value->u32_8);
  FUN_003ced48(value->u32_c);
  FUN_003ced48(value->u32_10);
  FUN_003ced48(value->u32_14);
  FUN_003ced48(value->u32_18);
  FUN_003cec50(value->u32_50);
  FUN_003cec50(value->u32_54);
  if (value->s32_84 == 0)
  {
    return;
  }
  FUN_002f35a0(value->s32_84);
  return;
}
