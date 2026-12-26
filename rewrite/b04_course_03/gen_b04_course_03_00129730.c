/* GT PSP EBOOT 0x00129730 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00129730(Arg0Object_cb5409 *value, Arg1Object_6fd60c *value2, Arg2Object_c66591 *value3)
{
  u8 state;
  u8 result;
  u8 call_result;
  state = value->u8_14e;
  value2->u8_1c2 = value3->u8_5;
  call_result = '\x01';
  if (state != '\0')
  {
    call_result = state;
  }
  result = FUN_0012e4f8(value, value3->u8_9, value3->u8_a, value3->u8_8, call_result);
  value2->u8_1c0 = result;
  value2->u8_1c1 = value3->u8_4;
  value2->u8_1c3 = value3->u8_6;
  return;
}
