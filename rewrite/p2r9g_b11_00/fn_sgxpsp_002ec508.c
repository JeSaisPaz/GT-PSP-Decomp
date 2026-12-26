/* GT PSP EBOOT 0x002ec508 - leaf helper */
#include "p2r9g_b11_00.h"
s32 fn_sgxpsp_002ec508(u32 value, s32 value2, s32 value3, u32 value4)
{
  LocalView_p2r9g_b11_00_002ec508_ptr2 *object_ptr;
  LocalView_p2r9g_b11_00_002ec508_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002ec508_ptr2 *node_ptr;
  GT_PTR32(u8) *aux_ptr;
  s8 *temp_ptr;
  LocalView_p2r9g_b11_00_002ec508_ptr5 *record_ptr;
  if (1 < (value2 - 1U))
  {
    if ((gen_data_004dbb3c & 1) == 0)
    {
      return -1;
    }
    fn_str_s_s_d_s_68c5_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, (u8 *) ((__INTPTR_TYPE__) 0x1094), gen_str_0048e688, value2);
    return -1;
  }
  sceKernelWaitSema_00476a20(gen_data_0053e008, 1, 0);
  if (((s32) value) < 0)
  {
    record_ptr = 0;
    if ((-1) < ((s32 *) GT_LOAD_P(void, gen_ptr_0053e02c))[2])
    {
      record_ptr = GT_LOAD_P(void, gen_ptr_0053e02c);
    }
    if (record_ptr == 0)
    {
      if ((gen_data_004dbb3c & 1) != 0)
      {
        fn_str_s_s_d_s_02f4_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, (u8 *) ((__INTPTR_TYPE__) 0x10a2), gen_str_0048e678);
      }
      goto label_1;
    }
    label_2:
    if ((value3 != 0) || ((value3 = fn_sgxsys_35d9_002d44b4(value4, 1), value3 != 0)))
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ec508_ptr2, record_ptr->ptr_0);
      record_ptr->s32_24 = 0;
      record_ptr->s32_30 = 0;
      record_ptr->s32_34 = 0;
      record_ptr->s32_38 = 0;
      record_ptr->s32_c = 1;
      record_ptr->s8_10 = (s8) value2;
      record_ptr->u16_16 = 0x1000;
      record_ptr->s32_1c = value3;
      record_ptr->s32_20 = value4 & 0xfffffffc;
      record_ptr->u16_14 = 0x1000;
      record_ptr->s32_28 = 0;
      record_ptr->s32_2c = 0;
      record_ptr->u8_11 = 0;
      record_ptr->s32_3c = 0;
      if (((void *) node_ptr) != record_ptr)
      {
        GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ec508_ptr5, record_ptr->ptr_4));
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ec508_ptr5, record_ptr->ptr_4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) record_ptr);
        GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
        GT_STORE_P(record_ptr->ptr_0 , (void *) record_ptr);
      }
      object_ptr = GT_LOAD_P(void, gen_ptr_0053e018);
      GT_STORE_P(record_ptr->ptr_4 , (void *) gen_arru8_0053e018);
      GT_STORE_P(object_ptr->ptr_4 , (void *) record_ptr);
      GT_STORE_P(record_ptr->ptr_0 , (void *) object_ptr);
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002ec508_ptr5, record_ptr->ptr_4)->ptr_0 , (void *) record_ptr);
      sceKernelSignalSema_00476a08(gen_data_0053e008, 1);
      return record_ptr->s32_8;
    }

    if ((gen_data_004dbb3c & 1) == 0)
      goto label_1;
    temp_ptr = (void *) gen_str_0048e618;
    aux_ptr = gt_ptr_from_u32(0x10c2);
    value = value4;
  }
  else
    if (((s32) value) < ((s32) gen_data_0053e014))
  {
    record_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053e010)) + (value * 0x40));
    if ((record_ptr->s32_c & 1U) == 0)
      goto label_2;
    if ((gen_data_004dbb3c & 1) == 0)
      goto label_1;
    temp_ptr = (void *) gen_str_0048e638;
    aux_ptr = (void *) ((__INTPTR_TYPE__) 0x10af);
  }
  else
  {
    if ((gen_data_004dbb3c & 1) == 0)
      goto label_1;
    temp_ptr = (void *) gen_str_0048e658;
    aux_ptr = (void *) ((__INTPTR_TYPE__) 0x10b8);
  }
  fn_str_s_s_d_s_68c5_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, aux_ptr, temp_ptr, value);
  label_1:
  FUN_6e44_002d45c8(0);

  sceKernelSignalSema_00476a08(gen_data_0053e008, 1);
  return -1;
}
