/* GT PSP EBOOT 0x003733c0 - compare two resource descriptors after applying the same key */
#include "gen_bulk2_33_i.h"

u32 gen_33_i_003733c0(u32 value, GenObj_33_i_arg1_9266ff *value2, GenObj_33_i_arg1_9266ff *value3)
{
  u8 left_selector;
  u32 left_token;
  u8 right_selector;
  u32 right_token;
  u32 left_value[4];
  u32 right_value[4];

  left_selector = gen_callee_00371f68((u8 *)&value2->f_4 - value2->f_4);
  left_token = gen_callee2_00371edc(left_selector, value);
  gen_callee3_00371da0(left_selector, left_token, (void *)value2 + 8, left_value);
  right_selector = gen_callee_00371f68((u8 *)&value3->f_4 - value3->f_4);
  right_token = gen_callee2_00371edc(right_selector, value);
  gen_callee3_00371da0(right_selector, right_token, (void *)value3 + 8, right_value);
  if (left_value[0] <= right_value[0])
  {
    if (right_value[0] <= left_value[0])
    {
      return 0;
    }
    return 1;
  }
  return 0xffffffff;
}
