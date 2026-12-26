/* GT PSP EBOOT 0x001f2c34 - leaf helper */
#include "g2m_b07.h"
void fn_str_mfadeactor_001f2c34(u32 value, u32 value2, s32 value3, Arg3Object_feeb32 *value4)
{
  Frame_001f2c34 frame;
  LocalView_g2m_b07_001f2c34_ptr *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  Vtable_001f2c34_ptr *item_ptr;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_001f2b94(&frame.slot_40, gt_ptr_from_u32(value2));
    FUN_00165244(frame.slot_3c, value4);
    aux_ptr = (void *) ((__INTPTR_TYPE__) 0x3f800000);
    if (1 < value3)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, value4->ptr_4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a43c0);
        aux_ptr = GT_LOAD_P(void, gen_ptr_00000000);
      }
      item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[0]);
      aux_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_001f2c34_1, item_ptr->ptr_54)(object_ptr)));
    }
    temp_ptr = 0;
    if (2 < value3)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, value4->ptr_8);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a43c0);
        temp_ptr = GT_LOAD_P(void, gen_ptr_00000000);
      }
      else
      {
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      }
      temp_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_001f2c34_1, GT_LOAD_P(Vtable_001f2c34_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr)));
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40);
    if (GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40) == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a43ec, frame.slot_3c[0]);
    }
    FUN_001f2218(object_ptr, frame.slot_3c[0]);
    if (GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40) == 0)
    {
      FUN_00257b7c(gen_str_004a43ec);
      GT_STORE_P(((GT_PTR32(void) *) ((__INTPTR_TYPE__) 0x80))[0], (void *) aux_ptr);
    }
    else
    {
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40))[0x20], (void *) aux_ptr);
    }
    if (GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40) == 0)
    {
      FUN_00257b7c(gen_str_004a43ec);
      GT_STORE_P(((GT_PTR32(void) *) ((__INTPTR_TYPE__) 0x84))[0], (void *) temp_ptr);
    }
    else
    {
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40))[0x21], (void *) temp_ptr);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40);
    if (GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40) == 0)
    {
      FUN_00257b7c(gen_str_004a43ec);
      item_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40)->voidptr_0);
    }
    GT_LOAD_FN(Vcall_001f2c34_2, item_ptr->ptr_1a8)(object_ptr, 0);
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40);
    if (GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40) == 0)
    {
      FUN_00257b7c(gen_str_004a43ec);
      item_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40)->voidptr_0);
    }
    GT_LOAD_FN(Vcall_001f2c34_3, item_ptr->ptr_1a0)(object_ptr);
    if (GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40) == 0)
    {
      FUN_00257b7c(gen_str_004a43ec);
      item_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40)->voidptr_0);
    }
    GT_LOAD_FN(Vcall_001f2c34_2, item_ptr->ptr_1a8)(GT_LOAD_P(LocalView_g2m_b07_001f2c34_ptr, frame.slot_40), 1);
    FUN_002579ec(frame.slot_3c);
    FUN_002579ec(&frame.slot_40);
  }
  return;
}
