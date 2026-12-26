/* GT PSP EBOOT 0x002e3bd8 - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002e3bd8(u32 value, Arg1Object_cd6709 *value2)
{
  LocalView_g2m_b11_002e3bd8_tmp *object_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  u32 op_result;
  u32 computed;
  u32 response;
  u32 word;
  s32 state;
  result = value2->u32_4;
  response = value2->u32_8;
  computed = value2->u32_20;
  op_result = value2->u32_c;
  call_result = value2->u32_14;
  out_value = value2->u32_18;
  status_value = value2->u32_1c;
  word = value2->u32_10;
  FUN_002e353c(value, result, 0);
  state = FUN_002d81cc(response);
  if (state != 0)
  {
    object_ptr = (void *) FUN_002e3618(value, result, response, op_result, call_result, out_value, status_value, computed);
    if ((object_ptr != 0) && ((object_ptr->s16_40 = (s16) word, gen_data_0053ca34 != 0)))
    {
      object_ptr->u8_50 = 1;
    }
    FUN_002d8230(response);
  }
  return;
}
