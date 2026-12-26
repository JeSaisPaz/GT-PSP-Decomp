/* GT PSP EBOOT 0x00129bb4 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00129bb4(Arg0Object_aacbf6 *value, Arg1Object_c13d8b *value2, Arg2Object_6a02ac *value3)
{
  u8 result;
  u8 call_result;
  result = FUN_e8df_0012e4f8(value, value3->u8_4, value3->u8_5, value3->u8_3, value->u8_127);
  value2->u8_1a8 = result;
  call_result = FUN_e8df_0012e4f8(value, value3->u8_8, value3->u8_9, value3->u8_7, value->u8_128);
  value2->u8_1a9 = call_result;
  return;
}
