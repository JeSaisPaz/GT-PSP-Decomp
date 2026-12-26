/* GT PSP EBOOT 0x002d7508 - leaf helper */
#include "p2r9g_b11_00.h"
s32 fn_sgxres_002d7508(Arg0Object_011d49 *value)
{
  Frame_002d7508 frame;
  Arg0Object_011d49 *object_ptr;
  u32 word;
  u32 *aux_ptr;
  LocalView_p2r9g_b11_00_002d7508_ptr2 *item_ptr;
  s32 offset;
  LocalView_p2r9g_b11_00_002d7508_ptr3 *node_ptr;
  u32 result;
  u32 *temp_ptr;
  s8 *call_ptr;
  LocalView_p2r9g_b11_00_002d7508_ptr6 *record_ptr;
  if ((((u32) ((__UINTPTR_TYPE__) value)) & 0xf) == 0)
  {
    object_ptr = (void *) FUN_002d7314(value);
    if (object_ptr != 0)
    {
      FUN_002e7808();
      record_ptr = 0;
      if ((-1) < ((s32 *) GT_LOAD_P(void, gen_ptr_0053c648))[2])
      {
        record_ptr = GT_LOAD_P(void, gen_ptr_0053c648);
      }
      if ((record_ptr != 0) && ((node_ptr = (void *) GT_LOAD_P(Arg0Object_011d49, record_ptr->ptr_0), ((void *) node_ptr) != record_ptr)))
      {
        GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7508_ptr6, record_ptr->ptr_4));
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7508_ptr6, record_ptr->ptr_4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) record_ptr);
        GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
        GT_STORE_P(record_ptr->ptr_0 , (void *) record_ptr);
      }
      FUN_002e782c();
      if (record_ptr == 0)
      {
        if ((gen_data_004dbb3c & 2) == 0)
        {
          return -1;
        }
        fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048cd44, 0x147, gen_str_0048cd7c);
        return -1;
      }
      record_ptr->s32_c = 1;
      record_ptr->u8_10 = 0;
      GT_STORE_P(record_ptr->ptr_14 , (void *) value);
      object_ptr = (Arg0Object_011d49 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) value) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, value->voidptr_4)))));
      if (value->s32_4 == 0)
      {
        object_ptr = 0;
      }
      GT_STORE_P(record_ptr->ptr_18 , (void *) object_ptr);
      object_ptr = (void *) FUN_002d733c(value, 0x444e4752, 0);
      GT_STORE_P(record_ptr->ptr_1c , (void *) object_ptr);
      offset = 0;
      if (object_ptr != 0)
      {
        offset = object_ptr->s32_4;
      }
      record_ptr->s32_20 = offset;
      object_ptr = (void *) FUN_002d733c(value, 0x45564157, 0);
      GT_STORE_P(record_ptr->ptr_24 , (void *) object_ptr);
      object_ptr = (void *) FUN_002d733c(value, 0x52555357, 0);
      GT_STORE_P(record_ptr->ptr_2c , (void *) object_ptr);
      object_ptr = (void *) FUN_002d733c(value, 0x4b524d57, 0);
      GT_STORE_P(record_ptr->ptr_28 , (void *) object_ptr);
      object_ptr = 0;
      if (GT_LOAD_P(Arg0Object_011d49, record_ptr->ptr_24) != 0)
      {
        object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(Arg0Object_011d49, record_ptr->ptr_24)->voidptr_4);
      }
      GT_STORE_P(record_ptr->ptr_30 , (void *) object_ptr);
      object_ptr = (void *) FUN_002d733c(value, 0x44514553, 0);
      GT_STORE_P(record_ptr->ptr_34 , (void *) object_ptr);
      offset = 0;
      if (object_ptr != 0)
      {
        offset = object_ptr->s32_4;
      }
      record_ptr->s32_38 = offset;
      object_ptr = (void *) FUN_c2c6_002d733c(value, 0x454d414e, frame.slot_20);
      GT_STORE_P(record_ptr->ptr_3c , (void *) object_ptr);
      offset = 0;
      if (object_ptr != 0)
      {
        offset = object_ptr->s32_4;
      }
      temp_ptr = (void *) GT_LOAD_P(Arg0Object_011d49, record_ptr->ptr_3c);
      record_ptr->s32_40 = offset;
      word = 0;
      if (temp_ptr != 0)
      {
        word = (*temp_ptr) & 1;
      }
      record_ptr->s32_44 = word;
      if ((temp_ptr == 0) || ((aux_ptr = (u32 *) ((((u8 *) temp_ptr) + ((offset * 2) * 4)) + 8), ((*temp_ptr) & 2) == 0)))
      {
        aux_ptr = 0;
      }
      GT_STORE_P(record_ptr->ptr_48 , (void *) aux_ptr);
      record_ptr->s32_4c = ((s32) ((__INTPTR_TYPE__) temp_ptr)) + frame.slot_20[0];
      object_ptr = (void *) FUN_002d733c(value, 0x52534441, 0);
      GT_STORE_P(record_ptr->ptr_50 , (void *) object_ptr);
      offset = 0;
      if (object_ptr != 0)
      {
        offset = object_ptr->s32_4;
      }
      record_ptr->s32_54 = offset;
      object_ptr = (void *) FUN_002d733c(value, 0x53535542, 0);
      GT_STORE_P(record_ptr->ptr_58 , (void *) object_ptr);
      offset = 0;
      if (object_ptr != 0)
      {
        offset = object_ptr->s32_4;
      }
      record_ptr->s32_5c = offset;
      object_ptr = (void *) FUN_002d733c(value, 0x50535542, 0);
      GT_STORE_P(record_ptr->ptr_60 , (void *) object_ptr);
      offset = 0;
      if (object_ptr != 0)
      {
        offset = object_ptr->s32_4;
      }
      record_ptr->s32_64 = offset;
      object_ptr = (void *) FUN_002d733c(value, 0x464e4f43, 0);
      GT_STORE_P(record_ptr->ptr_68 , (void *) object_ptr);
      offset = 0;
      if (object_ptr != 0)
      {
        offset = object_ptr->s32_4;
      }
      record_ptr->s32_6c = offset;
      object_ptr = (void *) FUN_002d733c(value, 0x454e5554, 0);
      GT_STORE_P(record_ptr->ptr_70 , (void *) object_ptr);
      offset = 0;
      if (object_ptr != 0)
      {
        offset = object_ptr->s32_4;
      }
      record_ptr->s32_74 = offset;
      record_ptr->s32_78 = 0;
      record_ptr->s32_7c = 0;
      record_ptr->s32_80 = 0;
      record_ptr->s32_84 = 0;
      record_ptr->s32_88 = 0;
      FUN_00332018(((void *) record_ptr) + 0x8c, 0, 0x10c);
      record_ptr->s32_198 = 0;
      node_ptr = ((void *) record_ptr) + 0x19c;
      offset = 3;
      object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_8);
      do
      {
        offset = offset + (-1);
        node_ptr->s16_0 = (s16) ((__INTPTR_TYPE__) object_ptr);
        node_ptr = (LocalView_p2r9g_b11_00_002d7508_ptr3 *) (((u8 *) node_ptr) + 2);
      }
      while ((-1) < offset);
      record_ptr->u16_12 = 0xffff;
      record_ptr->s32_1a4 = 0;
      FUN_002e7808();
      node_ptr = (void *) GT_LOAD_P(Arg0Object_011d49, record_ptr->ptr_0);
      if (((void *) node_ptr) != record_ptr)
      {
        GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7508_ptr6, record_ptr->ptr_4));
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7508_ptr6, record_ptr->ptr_4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) record_ptr);
        GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
        GT_STORE_P(record_ptr->ptr_0 , (void *) record_ptr);
      }
      object_ptr = GT_LOAD_P(void, gen_ptr_0053c634);
      GT_STORE_P(record_ptr->ptr_4 , (void *) gen_arru8_0053c634);
      GT_STORE_P(object_ptr->ptr_4 , (void *) ((void *) record_ptr));
      GT_STORE_P(record_ptr->ptr_0 , (void *) object_ptr);
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002d7508_ptr6, record_ptr->ptr_4)->ptr_0 , (void *) record_ptr);
      FUN_002d95e0(record_ptr);
      FUN_002e782c();
      object_ptr = (void *) FUN_002d9b18(value);
      if (object_ptr == 0)
      {
        object_ptr = (void *) GT_LOAD_P(Arg0Object_011d49, record_ptr->ptr_70);
      }
      else
      {
        fn_str_attachbody_002d7938(record_ptr->s32_8, object_ptr);
        object_ptr = (void *) GT_LOAD_P(Arg0Object_011d49, record_ptr->ptr_70);
      }
      if (object_ptr == 0)
      {
        return record_ptr->s32_8;
      }
      FUN_002de088(1);
      return record_ptr->s32_8;
    }
    if ((gen_data_004dbb3c & 1) == 0)
    {
      return -1;
    }
    call_ptr = (void *) gen_str_0048cd94;
    result = 0x136;
  }
  else
  {
    if ((gen_data_004dbb3c & 1) == 0)
    {
      return -1;
    }
    call_ptr = (void *) gen_str_0048cdb0;
    result = 0x12e;
  }
  fn_str_s_s_d_s_a060_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cd44, result, call_ptr, value);
  return -1;
}
