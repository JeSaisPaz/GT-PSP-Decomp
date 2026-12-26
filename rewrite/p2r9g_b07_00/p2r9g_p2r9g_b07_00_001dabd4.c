/* GT PSP EBOOT 0x001dabd4 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001dabd4(Arg0Object_135c00 *value, Arg1Object_e18f29 *object2)
{
  Frame_001dabd4 frame;
  u32 offset;
  u32 delta;
  s32 distance;
  LocalView_p2r9g_b07_00_001dabd4_ptr *object_ptr;
  LocalView_p2r9g_b07_00_001dabd4_ptr2 *item_ptr;
  s32 stride;
  u32 result;
  Vtable_001dabd4_tmp4 *node_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr, object2->ptr_0);
  distance = ((s32) ((value->u32_140 ^ 0x80) << 0x18)) >> 0x1f;
  GT_STORE_P(frame.slot_40 , (void *) object2);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a34f8);
  }
  offset = GT_LOAD_FN(Vcall_001dabd4_1, GT_LOAD_P(Vtable_001dabd4_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr);
  if (offset == 0)
  {
    value = (Arg0Object_135c00 *) (((u8 *) (((void *) value) + (distance * (-0xc)))) + 0xe0);
    frame.slot_58 = value->s32_c;
    value->u32_c = 0;
    frame.slot_54 = value->u32_10;
    value->u32_10 = 0;
    frame.slot_50 = value->u32_14;
    value->u32_14 = 0;
    FUN_003ecbf0(frame.slot_58, frame.slot_54, frame.slot_70);
    if (frame.slot_58 != 0)
    {
      FUN_00331254(frame.slot_58);
    }
  }
  else
  {
    value = (Arg0Object_135c00 *) (((u8 *) (((void *) value) + (distance * (-0xc)))) + 0xe0);
    object_ptr = (void *) (&value->s32_c);
    delta = (value->s32_10 - value->s32_c) >> 3;
    if (offset < delta)
    {
      FUN_6c6e_003ed080(object_ptr, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_c)) + (offset * 8)), value->s32_10);
    }
    else
    {
      fn_str_vector_m_fill_insert_50e6_003ed768(object_ptr, value->s32_10, offset - delta, frame.slot_60);
    }
    delta = 0;
    do
    {
      item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_40)->voidptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
        distance = 0;
      }
      else
      {
        distance = GT_LOAD_P(Vtable_001dabd4_ptr2, item_ptr->ptr_0);
      }
      stride = delta * 8;
      GT_LOAD_FN(Vcall_001dabd4_2, GT_LOAD_P(Vtable_001dabd4_ptr2, item_ptr->ptr_0)->ptr_84)(&frame.slot_64, item_ptr, delta);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_64);
      distance = GT_LOAD_P(Vtable_001dabd4_ptr, object_ptr->ptr_0);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_64) == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      GT_LOAD_FN(Vcall_001dabd4_2, GT_LOAD_P(Vtable_001dabd4_ptr2, item_ptr->ptr_0)->ptr_84)(&frame.slot_68, item_ptr, 0);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_68);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_68) == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_68)))[0]);
      result = gt_fpu_bits(GT_LOAD_FN(Vcall_001dabd4_1_f, node_ptr->ptr_54)(item_ptr));
      *((u32 *) ((__INTPTR_TYPE__) (distance + stride))) = result;
      FUN_002579ec(&frame.slot_68);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_64);
      distance = GT_LOAD_P(Vtable_001dabd4_ptr, object_ptr->ptr_0);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_64) == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      GT_LOAD_FN(Vcall_001dabd4_2, GT_LOAD_P(Vtable_001dabd4_ptr2, item_ptr->ptr_0)->ptr_84)(&frame.slot_6c, item_ptr, 1);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_6c);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_6c) == 0)
      {
        FUN_00257b7c(gen_str_004a34f8);
      }
      node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b07_00_001dabd4_ptr2, frame.slot_6c)))[0]);
      delta = delta + 1;
      result = gt_fpu_bits(GT_LOAD_FN(Vcall_001dabd4_1_f, node_ptr->ptr_54)(item_ptr));
      *((u32 *) ((__INTPTR_TYPE__) ((distance + stride) + 4))) = result;
      FUN_002579ec(&frame.slot_6c);
      FUN_002579ec(&frame.slot_64);
    }
    while (offset != delta);
  }
  return;
}
