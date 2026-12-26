/* GT PSP EBOOT 0x0026ad00 - leaf helper */
#include "p2_b09_00.h"
u32 gen_p2_b09_00_0026ad00(u32 *object, Arg1Object_05e262 *object2, s32 value3, Arg3Object_0cd001 *object4)
{
  Frame_0026ad00 frame;
  s32 state;
  LocalView_p2_b09_00_0026ad00_ptr *object_ptr;
  u32 result;
  result = 0xffffffff;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026ad00_ptr, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0026ad00_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_0026ad00_1, GT_LOAD_P(Vtable_0026ad00_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_28, object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026ad00_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0026ad00_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_0026ad00_1, GT_LOAD_P(Vtable_0026ad00_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_24, object_ptr);
    result = 0;
    if (1 < value3)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026ad00_ptr, object4->ptr_4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ac6b8);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0026ad00_ptr, object_ptr->ptr_0);
      }
      result = GT_LOAD_FN(Vcall_0026ad00_2, GT_LOAD_P(Vtable_0026ad00_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    }
    result = FUN_4756_00389750(&frame.slot_28, GT_LOAD_P(u8, frame.slot_24), result, *((u32 *) (GT_LOAD_P(u8, frame.slot_24) + (-0xc))));
    if (((GT_LOAD_P(u8, frame.slot_24) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_24) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_24) + (-0xc), frame.slot_2f);
    }
    if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), &frame.slot_30);
    }
  }
  FUN_00281b1c(&frame.slot_2c, result);
  if (object != (&frame.slot_2c))
  {
    FUN_00257ad8(object, frame.slot_2c);
  }
  return FUN_002579ec(&frame.slot_2c);
}
