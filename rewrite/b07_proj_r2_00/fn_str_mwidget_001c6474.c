/* GT PSP EBOOT 0x001c6474 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mwidget_001c6474(u32 *object, u32 value2, s32 value3, Arg3Object_952095 *object4)
{
  Frame_001c6474 frame;
  s32 state;
  u32 *aux_ptr;
  LocalView_b07_proj_r2_00_001c6474_ptr2 *object_ptr;
  GT_STORE_P(frame.slot_44 , gen_arru8_00570fdc);
  if (value3 == 1)
  {
    fn_str_ill_insert_c4f7_003864c0(&frame.slot_44, gen_str_004a268c, 8);
  }
  else
    if (value3 == 2)
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c6474_ptr2, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c6474_ptr2, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001c6474_1, GT_LOAD_P(Vtable_001c6474_ptr2, object_ptr->ptr_0)->ptr_c)(&frame.slot_48, object_ptr);
    FUN_6c6e_003815e0(&frame.slot_44, &frame.slot_48);
    if ((GT_LOAD_P(u8, frame.slot_48) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff);
      if (state < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_48) + (-0xc), frame.slot_4e);
      }
    }
  }
  if ((*((s32 *) (GT_LOAD_P(u8, frame.slot_44) + (-0xc)))) != 0)
  {
    FUN_70d5_001c1850(&frame.slot_40, value2);
    FUN_001b6c14(frame.slot_3c);
    if (frame.slot_40 == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c6474_ptr2, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c6474_ptr2, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c6474_ptr2, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001c6474_1, GT_LOAD_P(Vtable_001c6474_ptr2, object_ptr->ptr_0)->ptr_c)(&frame.slot_4c, object_ptr);
    FUN_001c6288(frame.slot_40, frame.slot_3c, &frame.slot_4c, &frame.slot_44);
    if (((GT_LOAD_P(u8, frame.slot_4c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_4c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_4c) + (-0xc), &frame.slot_4f);
    }
    if (object != frame.slot_3c)
    {
      FUN_8cdc_00257ad8(object, frame.slot_3c[0]);
    }
    FUN_002579ec(frame.slot_3c);
    FUN_4202_002579ec(&frame.slot_40);
  }
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_44) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_44) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_50);
  }
  return;
}
