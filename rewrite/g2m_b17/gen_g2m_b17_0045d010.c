/* GT PSP EBOOT 0x0045d010 - leaf helper */
#include "g2m_b17.h"
u64 gen_g2m_b17_0045d010(u32 value, Arg1Object_cd63f9 *object2, Arg2Object_4b9ca7 *object3, Arg3Object_378358 *value4, u32 *object5, u32 value6)
{
  Frame_0045d010 frame;
  u8 word;
  u64 aux_ptr;
  u64 temp_ptr;
  u32 state;
  LocalView_g2m_b17_0045d010_tmp4 *object_ptr;
  LocalView_g2m_b17_0045d010_ptr *item_ptr;
  u32 status;
  LocalView_g2m_b17_0045d010_ptr2 *node_ptr;
  u32 data_word;
  u32 field_value;
  u64 raw_word;
  u64 call_ptr;
  u64 bits;
  field_value = object2->u32_0;
  node_ptr = (void *) GT_LOAD_P(LocalView_g2m_b17_0045d010_ptr2, object3->ptr_0);
  data_word = object2->u32_4;
  status = object3->u32_4;
  GT_STORE_P(frame.slot_40 , (void *) object5);
  state = FUN_003582b0(gen_arrs32_00573478);
  if ((GT_LOAD_P(LocalView_g2m_b17_0045d010_tmp4, value4->ptr_6c)->u32_8 <= state) || ((object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((state * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b17_0045d010_tmp4, value4->ptr_6c)->voidptr_4)))), object_ptr == 0)))
  {
    FUN_003569fc();
  }
  GT_STORE_P(frame.slot_68 , (void *) node_ptr);
  frame.slot_64 = status;
  GenStoreLE(&frame.slot_60, 0, 4, (u64) field_value);
  GenStoreLE(&frame.slot_60, 4, 4, (u64) data_word);
  call_ptr = fn_str_h_m_s_0045bbac(value, &frame.slot_60, &frame.slot_68, value4, GT_LOAD_P(LocalView_g2m_b17_NestedView_0045d010_5, frame.slot_40), value6, GT_LOAD_P(LocalView_g2m_b17_NestedView_0045d010_2, object_ptr->ptr_8)->u32_10);
  GenStoreLE(&frame.slot_60, 4, 4, (u64) ((s32) ((call_ptr) >> 0x20)));
  item_ptr = gt_ptr_from_u32((u32) call_ptr);
  bits = (((u64) 0xffffffff) << 32) | ((u32) ((__UINTPTR_TYPE__) item_ptr));
  raw_word = call_ptr;  /* original 0x45cea0/0x45ceac keeps the 45bbac v0/v1 return; returned at 0x45cef8/0x45cefc */
  temp_ptr = call_ptr;
  if ((item_ptr != 0) && ((aux_ptr = call_ptr, ((u32) GenLoadLE(&frame.slot_60, 4, 4)) == (-1))))
  {
    if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045d010_3, item_ptr->ptr_8)) < GT_LOAD_P(void, item_ptr->voidptr_c))
    {
      state = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045d010_3, item_ptr->ptr_8)->u8_0;
    }
    else
    {
      frame.slot_50 = call_ptr;
      frame.slot_60 = call_ptr;
      state = GT_LOAD_FN(Vcall_0045d010_1, GT_LOAD_P(Vtable_0045d010_ptr, item_ptr->ptr_0)->ptr_24)(item_ptr);
      raw_word = frame.slot_50;
      bits = frame.slot_60;
    }
    GenStoreLE(&frame.slot_60, 4, 4, (u64) ((s32) (((u64) bits) >> 0x20)));
    GenStoreLE(&frame.slot_60, 0, 4, (u64) ((u32) bits));
    GenStoreLE(&frame.slot_50, 4, 4, (u64) ((u32) (((u64) raw_word) >> 0x20)));
    GenStoreLE(&frame.slot_50, 0, 4, (u64) ((u32) raw_word));
    raw_word = (((u64) state) << 32) | ((u32) ((__UINTPTR_TYPE__) item_ptr));
    bits = (((u64) state) << 32) | ((u32) frame.slot_50);
    temp_ptr = ((((u64) ((u32) GenLoadLE(&frame.slot_50, 4, 4))) << 32) | ((u32) frame.slot_60));
    if (state == 0xffffffff)
    {
      raw_word = 0xffffffff00000000;
      bits = (((u64) state) << 32) | ((u32) frame.slot_50);
      temp_ptr = ((((u64) ((u32) GenLoadLE(&frame.slot_50, 4, 4))) << 32) | ((u32) frame.slot_60));
    }
  }
  GenStoreLE(&frame.slot_50, 4, 4, (u64) ((u32) ((temp_ptr) >> 0x20)));
  GenStoreLE(&frame.slot_60, 0, 4, (u64) ((u32) temp_ptr));
  GenStoreLE(&frame.slot_50, 0, 4, (u64) ((u32) bits));
  if (node_ptr == 0)
  {
    word = 1;
  }
  else
  {
    if (status == 0xffffffff)
    {
      if (((void *) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045d010_3, node_ptr->ptr_8)) < GT_LOAD_P(void, node_ptr->voidptr_c))
      {
        status = (u32) GT_LOAD_P(LocalView_g2m_b17_NestedView_0045d010_3, node_ptr->ptr_8)->u8_0;
      }
      else
      {
        status = GT_LOAD_FN(Vcall_0045d010_2, GT_LOAD_P(Vtable_0045d010_ptr2, node_ptr->ptr_0)->ptr_24)(node_ptr);
      }
    }
    word = status == 0xffffffff;
  }
  if (((s32) (((u64) bits) >> 0x20)) == (-1))
  {
    if (!word)
    {
      return raw_word;
    }
  }
  else
    if (word)
  {
    return raw_word;
  }
  GT_LOAD_P(LocalView_g2m_b17_NestedView_0045d010_5, frame.slot_40)->u32_0 = GT_LOAD_P(LocalView_g2m_b17_NestedView_0045d010_5, frame.slot_40)->u32_0 | 2;
  return raw_word;
}
