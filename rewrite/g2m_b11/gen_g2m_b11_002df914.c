/* GT PSP EBOOT 0x002df914 - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002df914(Arg0Object_2c4b28 *value, Arg1Object_e21b16 *value2)
{
  s16 word;
  LocalView_g2m_b11_002df914_tmp *object_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  s32 state;
  s32 status;
  result = value2->u32_4;
  out_value = value2->u32_c;
  word = GT_LOAD_P(LocalView_g2m_b11_NestedView_002df914_1, value->ptr_10)->s16_22;
  state = (s32) word;
  call_result = value2->u32_8;
  FUN_002df604(value, result);
  status = FUN_002d64d8(state);
  if (status != 0)
  {
    object_ptr = (void *) fn_sgxseq_002df158(value, result, 1, call_result, out_value);
    if (object_ptr == 0)
    {
      if ((-1) < state)
      {
        FUN_002d6528(state);
      }
    }
    else
    {
      object_ptr->s16_1c = word;
    }
  }
  return;
}
