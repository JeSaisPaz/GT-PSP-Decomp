/* GT PSP EBOOT 0x00291378 - leaf helper */
#include "p2_b10_00.h"
u32 gen_p2_b10_00_00291378(Arg0Object_ab4b06 *object, u32 *object2, u32 value3, Arg3Object_7b8ab3 *object4)
{
  Frame_00291378 frame;
  s32 state;
  s32 status;
  void *aux_ptr;
  void *temp_ptr;
  u32 result;
  LocalView_p2_b10_00_00291378_ptr *object_ptr;
  (void) value3;
  state = GT_LOAD_FN(Vcall_00291378_1, GT_LOAD_P(Vtable_00291378_object, object->ptr_0)->ptr_d8)(object);
  object_ptr = GT_LOAD_P(LocalView_p2_b10_00_00291378_ptr, object4->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ae11c);
  }
  status = GT_LOAD_FN(Vcall_00291378_3, GT_LOAD_P(Vtable_00291378_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
  if (state == status)
  {
    aux_ptr = (void *) GT_LOAD_FN(Vcall_00291378_2, GT_LOAD_P(Vtable_00291378_object, object->ptr_0)->ptr_dc)(object, 0);
    object_ptr = GT_LOAD_P(LocalView_p2_b10_00_00291378_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ae11c);
    }
    temp_ptr = (void *) GT_LOAD_FN(Vcall_00291378_2, GT_LOAD_P(Vtable_00291378_ptr, object_ptr->ptr_0)->ptr_dc)(object_ptr, 0);
    result = GT_LOAD_FN(Vcall_00291378_1, GT_LOAD_P(Vtable_00291378_object, object->ptr_0)->ptr_d8)(object);
    state = FUN_a961_00332170(aux_ptr, temp_ptr, result);
    FUN_00293a6c(frame.slot_2c, state == 0);
    if (object2 != frame.slot_2c)
    {
      FUN_8cdc_00257ad8(object2, frame.slot_2c[0]);
    }
    return FUN_002579ec(frame.slot_2c);
  }
  else
  {
    FUN_00293a6c(&frame.slot_30, 0);
    if (object2 != (&frame.slot_30))
    {
      FUN_00257ad8(object2, frame.slot_30);
    }
    return FUN_002579ec(&frame.slot_30);
  }
}
