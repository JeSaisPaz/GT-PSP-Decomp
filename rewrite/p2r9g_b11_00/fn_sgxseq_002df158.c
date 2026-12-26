/* GT PSP EBOOT 0x002df158 - leaf helper */
#include "p2r9g_b11_00.h"
VtableObject_p2r9g_b11_00_004dbc70 *fn_sgxseq_002df158(VtableObject_p2r9g_b11_00_004dbc70 *value, s32 value2, s32 value3, s32 value4, s32 value5)
{
  VtableObject_p2r9g_b11_00_004dbc70 *object_ptr;
  VtableObject_p2r9g_b11_00_004dbc70 *item_ptr;
  u8 *aux_ptr;
  u32 word;
  VtableObject_p2r9g_b11_00_004dbc70 *node_ptr;
  u32 result;
  VtableObject_p2r9g_b11_00_004dbc70 *record_ptr;
  float value_f;
  record_ptr = 0;
  if ((-1) < ((s32 *) GT_LOAD_P(void, gen_ptr_0053c960))[2])
  {
    record_ptr = GT_LOAD_P(void, gen_ptr_0053c960);
  }
  if (record_ptr == 0)
  {
    if ((gen_data_004dbb3c & 2) != 0)
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048d45c, 0x1b2, gen_str_0048d4e8);
    }
  }
  else
  {
    if (value4 == 0)
    {
      result = 0;
      value_f = GenBitsF32((u32) gen_data_004b2120);
    }
    else
    {
      if (value4 != 1)
      {
        if ((gen_data_004dbb3c & 1) != 0)
        {
          fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048d45c, 0x1c3, gen_str_0048d4bc, value4);
        }
        goto label_1;
      }
      result = 1;
      value_f = 500000.0f;
    }
    object_ptr = (void *) fn_sgxport_03b7_002e29f4(result, value->u32_10);
    if ((-1) < ((s32) ((__INTPTR_TYPE__) object_ptr)))
    {
      record_ptr->s16_1a = (s16) ((__INTPTR_TYPE__) object_ptr);
      record_ptr->s32_8 = value2;
      record_ptr->s16_3e = (s16) value5;
      GT_STORE_P(record_ptr->ptr_10 , (void *) value);
      record_ptr->s32_14 = 0;
      record_ptr->u16_18 = 0xffff;
      record_ptr->u16_1c = 0xffff;
      record_ptr->u16_1e = 0xffff;
      record_ptr->u16_20 = 0xffff;
      record_ptr->s8_3d = (s8) value4;
      record_ptr->s8_3c = (s8) value3;
      record_ptr->s32_24 = value->s32_10 + 0xa8;
      GT_STORE_P(record_ptr->voidptr_28 , (void *) GT_LOAD_P(u8, gen_tbl_004dbc70[(value3 * 2) + value4]));
      GT_STORE_P(record_ptr->voidptr_2c , (void *) GT_LOAD_P(u8, gen_tbl_004dbc80[value3]));
      GT_STORE_P(record_ptr->voidptr_30 , (void *) GT_LOAD_P(u8, gen_tbl_004dbc88[value3]));
      GT_STORE_P(record_ptr->voidptr_34 , (void *) GT_LOAD_P(u8, gen_tbl_004dbc90[value3]));
      aux_ptr = (void *) GT_LOAD_P(u8, gen_tbl_004dbc98[value3]);
      record_ptr->s32_50 = (s32) gt_fpu_bits(GenDivF(value_f, gt_fpu_cvt_s_w(value5))); /* float field (swc1) */
      GT_STORE_P(record_ptr->ptr_38 , (void *) aux_ptr);
      record_ptr->s32_40 = 0;
      record_ptr->s32_44 = 0;
      record_ptr->s32_48 = 0;
      record_ptr->s32_4c = 0;
      record_ptr->u8_54 = 0;
      record_ptr->u8_55 = 0;
      record_ptr->u16_56 = 0;
      record_ptr->u16_58 = 0;
      record_ptr->u8_5a = 0;
      record_ptr->s32_5c = 0;
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b11_00_004dbc70, record_ptr->ptr_0);
      record_ptr->s32_6c = -1;
      record_ptr->u8_89 = 0xff;
      record_ptr->s32_60 = 0;
      record_ptr->s32_64 = 0;
      record_ptr->s32_68 = 0;
      record_ptr->u8_84 = 0;
      record_ptr->u8_85 = 0;
      record_ptr->u8_86 = 0;
      record_ptr->u8_87 = 0;
      record_ptr->u8_88 = 0xff;
      if (((void *) node_ptr) != record_ptr)
      {
        GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(VtableObject_p2r9g_b11_00_004dbc70, record_ptr->ptr_4));
        item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b11_00_004dbc70, record_ptr->ptr_4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) record_ptr);
        GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
        GT_STORE_P(record_ptr->ptr_0 , (void *) record_ptr);
      }
      object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b11_00_004dbc70, value->ptr_14);
      GT_STORE_P(record_ptr->ptr_4 , (void *) (&value->ptr_14));
      GT_STORE_P(object_ptr->ptr_4 , (void *) record_ptr);
      word = value->u32_c;
      item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b11_00_004dbc70, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_0 , (void *) object_ptr);
      value->u32_c = word | 2;
      GT_STORE_P(item_ptr->ptr_0 , (void *) record_ptr);
      return record_ptr;
    }
    if ((gen_data_004dbb3c & 2) != 0)
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048d45c, 0x1c9, gen_str_0048d4d8);
    }
    if ((-1) < ((s32) ((__INTPTR_TYPE__) object_ptr)))
    {
      FUN_002e2b34(object_ptr);
    }
  }
  label_1:
  if (record_ptr != 0)
  {
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b11_00_004dbc70, record_ptr->ptr_0);
    if (((void *) node_ptr) != record_ptr)
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(VtableObject_p2r9g_b11_00_004dbc70, record_ptr->ptr_4));
      item_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b11_00_004dbc70, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) record_ptr);
      GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
      GT_STORE_P(record_ptr->ptr_0 , (void *) record_ptr);
    }
    object_ptr = GT_LOAD_P(void, gen_ptr_0053c95c);
    GT_STORE_P(record_ptr->ptr_4 , (void *) gen_arru8_0053c95c);
    GT_STORE_P(object_ptr->ptr_4 , (void *) record_ptr);
    GT_STORE_P(record_ptr->ptr_0 , (void *) object_ptr);
    GT_STORE_P(GT_LOAD_P(VtableObject_p2r9g_b11_00_004dbc70, record_ptr->ptr_4)->ptr_0 , (void *) record_ptr);
  }

  return 0;
}
