/* GT PSP EBOOT 0x00208ba4 - leaf helper */
#include "g2m_b08.h"
void fn_str_mbuttonevent_00208ba4(u32 value, u32 value2, s32 value3, Arg3Object_889ca9 *value4)
{
  Frame_00208ba4 frame;
  u32 result;
  LocalView_g2m_b08_00208ba4_tmp2 *object_ptr;
  LocalView_g2m_b08_00208ba4_tmp3 *item_ptr;
  LocalView_g2m_b08_00208ba4_ptr *node_ptr;
  (void) value;
  (void) value2;
  if (value3 == 6)
  {
    FUN_00208b04(&frame.slot_30, gt_ptr_from_u32(value2));
    FUN_001a7370(&frame.slot_2c, value4);
    FUN_00165244(frame.slot_28, ((void *) value4) + 4);
    item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30);
    if (GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a5454);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30);
    item_ptr->u32_1c = frame.slot_2c;
    if (GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a5454);
    }
    item_ptr = 0;
    if (GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_28[0]) != 0)
    {
      FUN_00257a08(GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_28[0]));
      item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_28[0]);
    }
    if (object_ptr->s32_20 == 0)
    {
      GT_STORE_P(object_ptr->ptr_20 , (void *) ((void *) item_ptr));
    }
    else
    {
      FUN_00257930(object_ptr->s32_20);
      GT_STORE_P(object_ptr->ptr_20 , (void *) ((void *) item_ptr));
    }
    item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30);
    if (GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a5454);
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_ptr, value4->ptr_8);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_ptr, value4->ptr_8);
    }
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a53ec);
      object_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
    }
    result = GT_LOAD_FN(Vcall_00208ba4_1, GT_LOAD_P(Vtable_00208ba4_ptr, node_ptr->ptr_0)->ptr_3c)(node_ptr);
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30);
    item_ptr->u32_24 = result;
    if (GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a5454);
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_ptr, value4->ptr_c);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_ptr, value4->ptr_c);
    }
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a53ec);
      item_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
    }
    result = GT_LOAD_FN(Vcall_00208ba4_1, GT_LOAD_P(Vtable_00208ba4_ptr, node_ptr->ptr_0)->ptr_3c)(node_ptr);
    item_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30);
    object_ptr->u32_28 = result;
    if (GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a5454);
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_ptr, value4->ptr_10);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_ptr, value4->ptr_10);
    }
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a53ec);
      object_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_00208ba4_1_f, GT_LOAD_P(Vtable_00208ba4_ptr, node_ptr->ptr_0)->ptr_54)(node_ptr));
    item_ptr->u32_2c = result;
    if (GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a5454);
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_ptr, value4->ptr_14);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b08_00208ba4_ptr, value4->ptr_14);
    }
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a53ec);
      item_ptr = GT_LOAD_P(void, gen_ptr_00000000);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_00208ba4_1_f, GT_LOAD_P(Vtable_00208ba4_ptr, node_ptr->ptr_0)->ptr_54)(node_ptr));
    GT_LOAD_P(LocalView_g2m_b08_00208ba4_tmp3, frame.slot_30)->u32_30 = result;
    FUN_002579ec(frame.slot_28);
    FUN_002579ec(&frame.slot_2c);
    FUN_002579ec(&frame.slot_30);
  }
  return;
}
