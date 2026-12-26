/* GT PSP EBOOT 0x0028ef60 - leaf helper */
#include "g2m_b10.h"
u32 gen_g2m_b10_0028ef60(u32 value, u32 value2, s32 value3, Arg3Object_e8bd80 *object4)
{
  Frame_0028ef60 frame;
  s32 state;
  s32 status;
  LocalView_g2m_b10_0028ef60_ptr *object_ptr;
  LocalView_g2m_b10_0028ef60_ptr2 *item_ptr;
  FnPtr_0028ef60_ptr3 word;
  Vtable_0028ef60_tmp *node_ptr;
  (void) value;
  (void) value2;
  FUN_0028e548(&frame.slot_24, gt_ptr_from_u32(value2));
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b10_0028ef60_ptr, frame.slot_24);
  if (0 < value3)
  {
    if (GT_LOAD_P(LocalView_g2m_b10_0028ef60_ptr, frame.slot_24) == 0)
    {
      FUN_00257b7c(gen_str_004adfb0);
    }
    node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_g2m_b10_0028ef60_ptr, frame.slot_24)))[0]);
    item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b10_0028ef60_ptr2, object4->ptr_0);
    word = (FnPtr_0028ef60_ptr3) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0028ef60_ptr3, node_ptr->ptr_108));
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004adf74);
    }
    GT_LOAD_FN(Vcall_0028ef60_1, GT_LOAD_P(Vtable_0028ef60_ptr2, item_ptr->ptr_0)->ptr_c)(&frame.slot_28, item_ptr);
    (*word)(object_ptr, &frame.slot_28);
    if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), frame.slot_30);
    }
    if (value3 < 2)
    {
      state = FUN_00272a94();
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b10_0028ef60_ptr, frame.slot_24);
    }
    else
    {
      FUN_6c6e_0028e548(&frame.slot_2c, ((void *) object4) + 4);
      if (frame.slot_2c == 0)
      {
        FUN_00257b7c(gen_str_004adfb0);
      }
      FUN_4202_002579ec(&frame.slot_2c);
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b10_0028ef60_ptr, frame.slot_24);
      state = frame.slot_2c;
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004adfb0);
    }
    if (state == 0)
    {
      status = object_ptr->s32_38;
    }
    else
    {
      FUN_00257a08(state);
      status = object_ptr->s32_38;
    }
    if (status == 0)
    {
      object_ptr->s32_38 = state;
    }
    else
    {
      FUN_00257930(status);
      object_ptr->s32_38 = state;
    }
  }
  return FUN_002579ec(&frame.slot_24);
}
