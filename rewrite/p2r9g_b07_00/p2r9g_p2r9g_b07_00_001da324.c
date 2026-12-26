/* GT PSP EBOOT 0x001da324 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001da324(Arg0Object_57971f *value, Arg1Object_14c1c2 *object2)
{
  Frame_001da324 frame;
  u32 offset;
  u32 delta;
  s32 distance;
  LocalView_p2r9g_b07_00_001da324_ptr *object_ptr;
  LocalView_p2r9g_b07_00_001da324_ptr2 *item_ptr;
  s32 stride;
  u32 result;
  Vtable_001da324_tmp4 *node_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr, object2->ptr_0);
  distance = ((s32) ((value->u32_140 ^ 0x100) << 0x17)) >> 0x1f;
  GT_STORE_P(frame.slot_40 , (void *) object2);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a34f8);
  }
  offset = GT_LOAD_FN(Vcall_001da324_1, GT_LOAD_P(Vtable_001da324_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr);
  if (offset == 0)
  {
    value = (Arg0Object_57971f *) (((u8 *) (((void *) value) + (distance * (-0xc)))) + 0x100);
    frame.slot_58 = value->s32_4;
    value->u32_4 = 0;
    frame.slot_54 = value->u32_8;
    value->u32_8 = 0;
    frame.slot_50 = value->u32_c;
    value->u32_c = 0;
    FUN_003ecbf0(frame.slot_58, frame.slot_54, frame.slot_70);
    if (frame.slot_58 != 0)
    {
      FUN_00331254(frame.slot_58);
    }
  }
  else
  {
    value = (Arg0Object_57971f *) (((u8 *) (((void *) value) + (distance * (-0xc)))) + 0x100);
    object_ptr = (void *) (&value->s32_4);
    delta = (value->s32_8 - value->s32_4) >> 3;
    if (offset < delta)
    {
      FUN_6c6e_003ed080(object_ptr, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_4)) + (offset * 8)), value->s32_8);
    }
    else
    {
      fn_str_vector_m_fill_insert_50e6_003ed768(object_ptr, value->s32_8, offset - delta, frame.slot_60);
    }
    delta = 0;
    do
    {
      item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_40)->voidptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
        distance = 0;
      }
      else
      {
        distance = GT_LOAD_P(Vtable_001da324_ptr2, item_ptr->ptr_0);
      }
      stride = delta * 8;
      GT_LOAD_FN(Vcall_001da324_2, GT_LOAD_P(Vtable_001da324_ptr2, item_ptr->ptr_0)->ptr_84)(&frame.slot_64, item_ptr, delta);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_64);
      distance = GT_LOAD_P(Vtable_001da324_ptr, object_ptr->ptr_0);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_64) == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      GT_LOAD_FN(Vcall_001da324_2, GT_LOAD_P(Vtable_001da324_ptr2, item_ptr->ptr_0)->ptr_84)(&frame.slot_68, item_ptr, 0);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_68);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_68) == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_68)))[0]);
      result = gt_fpu_bits(GT_LOAD_FN(Vcall_001da324_1_f, node_ptr->ptr_54)(item_ptr));
      *((u32 *) ((__INTPTR_TYPE__) (distance + stride))) = result;
      FUN_002579ec(&frame.slot_68);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_64);
      distance = GT_LOAD_P(Vtable_001da324_ptr, object_ptr->ptr_0);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_64) == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      GT_LOAD_FN(Vcall_001da324_2, GT_LOAD_P(Vtable_001da324_ptr2, item_ptr->ptr_0)->ptr_84)(&frame.slot_6c, item_ptr, 1);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_6c);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_6c) == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b07_00_001da324_ptr2, frame.slot_6c)))[0]);
      delta = delta + 1;
      result = gt_fpu_bits(GT_LOAD_FN(Vcall_001da324_1_f, node_ptr->ptr_54)(item_ptr));
      *((u32 *) ((__INTPTR_TYPE__) ((distance + stride) + 4))) = result;
      FUN_002579ec(&frame.slot_6c);
      FUN_002579ec(&frame.slot_64);
    }
    while (offset != delta);
  }
  return;
}
