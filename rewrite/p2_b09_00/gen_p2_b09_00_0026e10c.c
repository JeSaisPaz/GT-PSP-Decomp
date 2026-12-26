/* GT PSP EBOOT 0x0026e10c - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_0026e10c(u8 *object, u32 value2, s32 value3, Arg3Object_6d2f29 *value4)
{
  Frame_0026e10c frame;
  u32 offset;
  s32 delta;
  u32 state;
  u32 result;
  LocalView_p2_b09_00_0026e10c_ptr *object_ptr;
  FnPtr_0026e10c_ptr2 value;
  Vtable_0026e10c_tmp4 *item_ptr;
  if (value3 == 3)
  {
    thunk_FUN_6c6e_00272abc(frame.slot_38, value4);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, value4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004aca60);
      delta = 0;
    }
    else
    {
      (void) delta;
    }
    offset = GT_LOAD_FN(Vcall_0026e10c_2, GT_LOAD_P(Vtable_0026e10c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, value4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004aca60);
    }
    delta = GT_LOAD_FN(Vcall_0026e10c_2, GT_LOAD_P(Vtable_0026e10c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0]);
    if (GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0]) == 0)
    {
      FUN_00257b7c(gen_str_004aca60);
    }
    state = GT_LOAD_FN(Vcall_0026e10c_2, GT_LOAD_P(Vtable_0026e10c_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0]);
    result = 0;
    if (offset < state)
    {
      if (GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0]) == 0)
      {
        FUN_70d5_00257b7c(gen_str_004aca60, 0);
      }
      state = GT_LOAD_FN(Vcall_0026e10c_2, GT_LOAD_P(Vtable_0026e10c_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0]);
      if (state < (offset + delta))
      {
        if (GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0]) == 0)
        {
          FUN_00257b7c(gen_str_004aca60);
          delta = 0;
        }
        else
        {
          delta = GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0])->u32_0;
        }
        delta = GT_LOAD_FN(Vcall_0026e10c_2, GT_LOAD_P(Vtable_0026e10c_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
        delta = delta - offset;
      }
      FUN_0026de70(&frame.slot_3c, value2);
      if (GT_LOAD_P(LocalView_p2_b09_00_0026e10c_obj2, frame.slot_3c) == 0)
      {
        FUN_00257b7c(gen_str_004aca94);
      }
      item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2_b09_00_0026e10c_obj2, frame.slot_3c)))[0]);
      value = GT_LOAD_FN(FnPtr_0026e10c_ptr2, item_ptr->ptr_10c);
      if (GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0]) == 0)
      {
        FUN_00257b7c(gen_str_004aca60);
      }
      result = GT_LOAD_FN(Vcall_0026e10c_1, GT_LOAD_P(Vtable_0026e10c_obj1, ((LocalView_p2_b09_00_0026e10c_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0]))->ptr_0)->ptr_dc)(GT_LOAD_P(LocalView_p2_b09_00_0026e10c_ptr, frame.slot_38[0]), offset);
      result = (*value)(GT_LOAD_P(LocalView_p2_b09_00_0026e10c_obj2, frame.slot_3c), result, delta);
      FUN_002579ec(&frame.slot_3c);
    }
    FUN_00281b1c(&frame.slot_40, result);
    if (((void *) object) != (&frame.slot_40))
    {
      FUN_00257ad8(object, frame.slot_40);
    }
    FUN_002579ec(&frame.slot_40);
    FUN_002579ec(frame.slot_38);
  }
  return;
}
