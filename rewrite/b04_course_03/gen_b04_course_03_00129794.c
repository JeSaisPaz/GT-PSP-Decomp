/* GT PSP EBOOT 0x00129794 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00129794(Arg0Object_5c4e7d *value, Arg1Object_459490 *value2, Arg2Object_be55ff *value3)
{
  u8 result;
  u8 state;
  u8 call_result;
  u8 out_value;
  u8 status_value;
  state = value->u8_14f;
  if (state == '\0')
  {
    state = '\x01';
  }
  result = FUN_0012e4f8(value, value3->u8_5, value3->u8_6, value3->u8_4, state);
  value2->u8_1ba = result;
  value2->u8_1bb = value3->u8_8;
  call_result = FUN_e8df_0012e4f8(value, value3->u8_b, value3->u8_c, value3->u8_a, value->u8_150);
  value2->u8_1bc = call_result;
  state = value->u8_151;
  if (state == '\0')
  {
    state = '\x01';
  }
  out_value = FUN_0012e4f8(value, value3->u8_10, value3->u8_11, value3->u8_f, state);
  value2->u8_1bd = out_value;
  value2->u8_1be = value3->u8_13;
  status_value = FUN_e8df_0012e4f8(value, value3->u8_16, value3->u8_17, value3->u8_15, value->u8_152);
  value2->u8_1bf = status_value;
  value2->u8_1b8 = (((value3->u8_14 << 6) | ((value3->u8_e & 3) << 4)) | ((value3->u8_9 & 3) << 2)) | (value3->u8_3 & 3);
  return;
}
