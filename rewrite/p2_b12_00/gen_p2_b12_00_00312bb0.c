/* GT PSP EBOOT 0x00312bb0 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_00312bb0(Arg0Object_b52f4a *object, Arg1Object_2f1e2f *value2, u32 value3)
{
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  u32 op_result;
  u32 computed;
  status_value = value2->u32_a0;
  result = GT_LOAD_FN(Vcall_00312bb0_1, GT_LOAD_P(Vtable_00312bb0_object, object->ptr_0)->ptr_a0)(object, 0, gt_ptr_from_u32(value3));
  op_result = GT_LOAD_FN(Vcall_00312bb0_1, GT_LOAD_P(Vtable_00312bb0_object, object->ptr_0)->ptr_a0)(object, status_value, 0);
  call_result = FUN_e041_00313a98(result);
  out_value = FUN_e041_00313a98(op_result);
  computed = GT_LOAD_FN(Vcall_00312bb0_2, GT_LOAD_P(Vtable_00312bb0_object, object->ptr_0)->ptr_b4)(object, call_result, out_value);
  value2->u32_a8 = computed;
  FUN_00313aa8(result);
  return FUN_00313aa8(op_result);
}
