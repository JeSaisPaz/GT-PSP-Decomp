/* GT PSP EBOOT 0x00176588 - leaf helper */
#include "p2r2_b05_00.h"
void fn_str_mmanager_00176588(u32 value, u32 value2, s32 value3, Arg3Object_85ae15 *object4)
{
  Frame_00176588 frame;
  s32 state;
  LocalView_p2r2_b05_00_00176588_ptr *object_ptr;
  s32 *aux_ptr;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    aux_ptr = &frame.slot_24;
    FUN_001c5c34(aux_ptr);
    if (frame.slot_24 == 0)
    {
      FUN_00257b7c(gen_str_0049f268);
    }
    FUN_00381eb8(&frame.slot_28, gen_arru8_00487dbc, frame.slot_3c);
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176588_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00176588_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_00176588_1, GT_LOAD_P(Vtable_00176588_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    fn_str_mgpbdata_001c5024(frame.slot_24, &frame.slot_28, &frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_3d);
    }
    if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), &frame.slot_3e);
    }
  }
  else
  {
    if (value3 != 2)
    {
      return;
    }
    aux_ptr = &frame.slot_30;
    FUN_001c5c34(aux_ptr);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_0049f268);
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176588_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176588_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00176588_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_00176588_1, GT_LOAD_P(Vtable_00176588_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_34, object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2r2_b05_00_00176588_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00176588_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_00176588_1, GT_LOAD_P(Vtable_00176588_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_38, object_ptr);
    fn_str_mgpbdata_001c5024(frame.slot_30, &frame.slot_34, &frame.slot_38);
    if (((GT_LOAD_P(u8, frame.slot_38) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), &frame.slot_3f);
    }
    if (((GT_LOAD_P(u8, frame.slot_34) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_34) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_34) + (-0xc), &frame.slot_40);
    }
  }
  FUN_4202_002579ec(aux_ptr);
  return;
}
