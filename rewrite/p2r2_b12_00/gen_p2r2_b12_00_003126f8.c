/* GT PSP EBOOT 0x003126f8 - leaf helper */
#include "p2r2_b12_00.h"
void *gen_p2r2_b12_00_003126f8(Arg0Object_3cc442 *object, void *value2, Arg2Object_949692 *value3)
{
  Frame_003126f8 frame;
  s32 offset;
  s32 delta;
  u32 result;
  u8 *aux_ptr;
  u32 call_result;
  s32 out_value;
  if (value3 == 0)
  {
    value3 = FUN_00313b84();
    if (value3 == 0)
    {
      return 0;
    }
  }
  else
  {
    FUN_00313a20(value3);
  }
  GT_STORE_P(value3->ptr_38 , object);
  offset = FUN_9c7e_00331f60(GT_LOAD_P(u32, object->ptr_a0));
  delta = FUN_9c7e_00331f60(value2);
  out_value = (offset + 2) + delta;
  result = FUN_00313a88(out_value);
  FUN_00313ae4(value3, result);
  aux_ptr = FUN_00313a98(result);
  frame.slot_28 = 0;
  *aux_ptr = 0;
  GT_STORE_P(frame.slot_30 , aux_ptr);
  frame.slot_2c = out_value;
  FUN_0031f928(&frame.slot_30, GT_LOAD_P(u32, object->ptr_a0));
  call_result = FUN_0031f7d8(object->s32_a4, value2);
  FUN_0031fa70(&frame.slot_30, call_result);
  GT_LOAD_FN(Vcall_003126f8_1, GT_LOAD_P(Vtable_003126f8_object, object->ptr_0)->ptr_9c)(object, aux_ptr, frame.slot_28);
  FUN_00313aa8(result);
  FUN_0030cbb4(object, value3);
  return value3;
}
