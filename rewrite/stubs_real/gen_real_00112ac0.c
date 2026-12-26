/* GT PSP EBOOT 0x00112ac0 - leaf helper */
#include "stubs_real.h"
u32 gen_real_00112ac0(Arg0Object_3a3f94 *value, Arg1Object_110304 *object2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  u8 word;
  u8 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  void *aux_ptr;
  u32 op_result;
  aux_ptr = ((void *) value) + 4;
  FUN_00106ec4(aux_ptr);
  call_result = GT_LOAD_FN(Vcall_00112ac0_1, GT_LOAD_P(Vtable_00112ac0_object2, object2->ptr_0)->ptr_5c)(object2);
  if ((call_result & 0x400) == 0)
  {
    word = 1;
    op_result = 1;
    if (value3 != '\0')
      goto label_1;
  }
  word = 0;
  op_result = 0;
  label_1:
  out_value = GT_LOAD_FN(Vcall_00112ac0_1, GT_LOAD_P(Vtable_00112ac0_object2, object2->ptr_0)->ptr_50)(object2);

  FUN_00107030(aux_ptr, 0, (out_value & 3) >> 1);
  FUN_00107030(aux_ptr, 4, op_result);
  status_value = 0;
  if (word && ((status_value = 1, (out_value & 1) == 0)))
  {
    status_value = 0;
  }
  FUN_00107030(aux_ptr, 2, status_value);
  status_value = 0;
  if (word && ((status_value = 1, (out_value & 4) == 0)))
  {
    status_value = 0;
  }
  FUN_00107030(aux_ptr, 7, status_value);
  status_value = 0;
  if (word && ((status_value = 1, (out_value & 8) == 0)))
  {
    status_value = 0;
  }
  FUN_00107030(aux_ptr, 3, status_value);
  status_value = 0;
  if (word && ((status_value = 1, (out_value & 0x10) == 0)))
  {
    status_value = 0;
  }
  FUN_00107030(aux_ptr, 10, status_value);
  if ((!word) || ((status_value = 1, (out_value & 0x20) == 0)))
  {
    status_value = 0;
  }
  FUN_00107030(aux_ptr, 0xb, status_value);
  FUN_00106eac(aux_ptr, op_result, call_result & 1);
  result = FUN_00107014(aux_ptr, 2);
  value->u8_15 = result;
  return (u8) (result);
}
