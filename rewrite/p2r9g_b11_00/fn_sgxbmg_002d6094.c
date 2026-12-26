/* GT PSP EBOOT 0x002d6094 - leaf helper */
#include "p2r9g_b11_00.h"
s32 fn_sgxbmg_002d6094(u32 value, void *value2, s32 value3, s32 value4)
{
  LocalView_p2r9g_b11_00_002d6094_tmp *object_ptr;
  s32 offset;
  LocalView_p2r9g_b11_00_002d6094_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002d6094_ptr2 *node_ptr;
  u8 *aux_ptr;
  u32 result;
  s8 *temp_ptr;
  LocalView_p2r9g_b11_00_002d6094_ptr5 *record_ptr;
  LocalView_p2r9g_b11_00_002d6094_ptr2 *owner_ptr;
  u32 word;
  word = 0;
  owner_ptr = 0;
  record_ptr = 0;
  if ((((s32) value) < 0) || ((object_ptr = (void *) FUN_002d6718(value), ((s32) (((u32) value3))) <= ((s32) (((u32) ((__UINTPTR_TYPE__) object_ptr)))))))
  {
    FUN_002e7808();
    record_ptr = 0;
    if ((-1) < ((s32 *) GT_LOAD_P(void, gen_ptr_0053c614))[2])
    {
      record_ptr = GT_LOAD_P(void, gen_ptr_0053c614);
    }
    if ((record_ptr != 0) && ((node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr2, record_ptr->ptr_0), ((void *) node_ptr) != record_ptr)))
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr5, record_ptr->ptr_4));
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr5, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) record_ptr);
      GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
      GT_STORE_P(record_ptr->ptr_0 , (void *) record_ptr);
    }
    FUN_002e782c();
    if (record_ptr == 0)
    {
      if ((gen_data_004dbb3c & 2) != 0)
      {
        fn_str_s_s_d_s_e2aa_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048cb68, 0xc2, gen_str_0048cbfc, value2, value3);
      }
      goto label_1;
    }
    if (((s32) value) < 0)
    {
      if ((value2 != 0) || ((value2 = (void *) fn_sgxsys_9ec7_002d44b4(value3, 0), owner_ptr = value2, value2 != 0)))
      {
        label_2:
        record_ptr->u16_10 = 1;

        record_ptr->s16_12 = (s16) value;
        GT_STORE_P(record_ptr->ptr_18 , (void *) owner_ptr);
        GT_STORE_P(record_ptr->ptr_28 , (void *) value2);
        record_ptr->s32_2c = value3;
        record_ptr->s32_44 = value4;
        record_ptr->s32_54 = -1;
        record_ptr->s32_c = 1;
        record_ptr->u8_14 = 0;
        record_ptr->u8_15 = 0;
        record_ptr->u8_16 = 0;
        record_ptr->u8_17 = 0;
        GT_STORE_P(record_ptr->ptr_1c , (void *) value2);
        record_ptr->s32_20 = value3;
        record_ptr->s32_24 = value3;
        record_ptr->s32_30 = 0;
        record_ptr->s32_34 = 0;
        record_ptr->s32_38 = 0;
        record_ptr->s32_3c = 0;
        record_ptr->s32_40 = 0;
        record_ptr->s32_48 = 0;
        record_ptr->s32_4c = 0;
        record_ptr->s32_50 = -1;
        FUN_002e7808();
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr2, record_ptr->ptr_0);
        if (((void *) node_ptr) != record_ptr)
        {
          GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr5, record_ptr->ptr_4));
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr5, record_ptr->ptr_4);
          GT_STORE_P(record_ptr->ptr_4 , (void *) record_ptr);
          GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
          GT_STORE_P(record_ptr->ptr_0 , (void *) record_ptr);
        }
        owner_ptr = GT_LOAD_P(void, gen_ptr_0053c600);
        GT_STORE_P(record_ptr->ptr_4 , (void *) gen_arru8_0053c600);
        GT_STORE_P(owner_ptr->ptr_4 , (void *) record_ptr);
        GT_STORE_P(record_ptr->ptr_0 , (void *) owner_ptr);
        GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr5, record_ptr->ptr_4)->ptr_0 , (void *) record_ptr);
        FUN_002e782c();
        return record_ptr->s32_8;
      }
      if ((gen_data_004dbb3c & 2) == 0)
        goto label_1;
      temp_ptr = (void *) gen_str_0048cbe0;
      result = 0xf9;
      aux_ptr = GT_LOAD_P(void, gen_ptr_004dbb44);
    }
    else
    {
      object_ptr = (void *) FUN_002d64d8(value);
      if (object_ptr == 0)
        goto label_1;
      object_ptr = (void *) FUN_002d6b0c(value);
      word = 1;
      if (object_ptr != 0)
      {
        if ((gen_data_004dbb3c & 1) == 0)
          goto label_1;
        temp_ptr = (void *) gen_str_0048cba0;
        result = 0xd7;
        goto label_3;
      }
      object_ptr = (void *) FUN_002d6718(value);
      if (((s32) (((u32) value3))) <= ((s32) (((u32) ((__UINTPTR_TYPE__) object_ptr)))))
      {
        object_ptr = (void *) fn_sgxbmg_002d5e74(value, 0);
        offset = object_ptr->s32_2c - value3;
        object_ptr->s32_20 = object_ptr->s32_20 - value3;
        value2 = ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_28)) + offset;
        object_ptr->s32_2c = offset;
        if ((object_ptr->s32_30 != 0) || (object_ptr->s32_34 != 0))
        {
          fn_str_alignbuf_002d6644(value, record_ptr->s32_30, record_ptr->s32_34);
        }
        goto label_2;
      }
      if ((gen_data_004dbb3c & 1) == 0)
        goto label_1;
      temp_ptr = (void *) gen_str_0048cbc0;
      result = 0xdf;
      aux_ptr = GT_LOAD_P(void, gen_ptr_004dbb40);
    }
    fn_str_s_s_d_s_9c4c_002d43b8(aux_ptr, gen_str_0048cb68, result, temp_ptr, value3);
  }
  else
  {
    if ((gen_data_004dbb3c & 1) == 0)
      goto label_1;
    temp_ptr = (void *) gen_str_0048cc18;
    result = 0xb0;
    label_3:
    fn_str_s_s_d_s_d5b3_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048cb68, result, temp_ptr);

  }
  label_1:
  if ((word & ((~value) >> 0x1f)) != 0)
  {
    FUN_002d6528(value);
  }

  if (record_ptr != 0)
  {
    FUN_002e7808();
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr2, record_ptr->ptr_0);
    if (((void *) node_ptr) != record_ptr)
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr5, record_ptr->ptr_4));
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr5, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) record_ptr);
      GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
      GT_STORE_P(record_ptr->ptr_0 , (void *) record_ptr);
    }
    owner_ptr = GT_LOAD_P(void, gen_ptr_0053c610);
    GT_STORE_P(record_ptr->ptr_4 , (void *) gen_arru8_0053c610);
    GT_STORE_P(owner_ptr->ptr_4 , (void *) record_ptr);
    GT_STORE_P(record_ptr->ptr_0 , (void *) owner_ptr);
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002d6094_ptr5, record_ptr->ptr_4)->ptr_0 , (void *) record_ptr);
    FUN_002e782c();
  }
  return -1;
}
