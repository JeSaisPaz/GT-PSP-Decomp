/* GT PSP EBOOT 0x002e9688 - leaf helper */
#include "p2r9g_b11_00.h"
u32 fn_sgxpsp_002e9688(u32 value, u8 value2, s32 value3, u8 value4, u32 value5, u32 value6, u32 value7, u8 value8, s32 value9)
{
  u16 word;
  s32 offset;
  void *aux_ptr;
  u32 data_word;
  LocalView_p2r9g_b11_00_002e9688_tmp4 *object_ptr;
  if (value3 == 0x69)
  {
    label_1:
    word = 0x1001;

    data_word = 0x2000;
  }
  else
  {
    if (value3 < 0x6a)
    {
      if (value3 == 0x34)
        goto label_1;
      if (value3 < 0x35)
      {
        offset = 0x30;
        if (value3 == 0x20)
          goto label_2;
      }
      else
      {
        if (value3 == 0x42)
          goto label_1;
        if (value3 < 0x43)
        {
          offset = 0x40;
        }
        else
        {
          offset = 0x60;
        }
      }
      label_3:
      if (value3 != offset)
      {
        if ((gen_data_004dbb3c & 1) == 0)
        {
          return 0xffffffff;
        }
        fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0x968, gen_str_0048e304, value3);
        return 0xffffffff;
      }

    }
    else
      if (value3 != 0xc0)
    {
      if (value3 < 0xc1)
      {
        if (value3 == 0x84)
          goto label_1;
        if (value3 < 0x85)
        {
          offset = 0x80;
        }
        else
        {
          offset = 0xa0;
        }
      }
      else
      {
        if (value3 == 0x140)
          goto label_2;
        if (value3 < 0x141)
        {
          offset = 0x100;
        }
        else
        {
          offset = 0x160;
        }
      }
      goto label_3;
    }
    label_2:
    word = 0x1000;

    data_word = 0x4000;
  }
  offset = 0;
  if (0 < ((s32) gen_data_0053df4c))
  {
    object_ptr = GT_LOAD_P(void, gen_ptr_0053df48);
    do
    {
      offset = offset + 1;
      if (object_ptr->s8_38 == '\0')
      {
        object_ptr->u32_8 = value;
        fn_str_getplayinfo_002dcbac(value, 0, 0, 0, 0, ((void *) object_ptr) + 0xc);
        object_ptr->u32_20 = value5;
        object_ptr->u32_24 = value6;
        object_ptr->u32_28 = value7;
        object_ptr->u8_38 = 0;
        object_ptr->u16_30 = word;
        object_ptr->s16_32 = (s16) value3;
        object_ptr->u8_35 = value4;
        object_ptr->u8_36 = value2;
        object_ptr->u8_3e = value8;
        object_ptr->u16_42 = 0x1000;
        object_ptr->u32_2c = 0xffffffff;
        object_ptr->u8_34 = 0xff;
        object_ptr->u8_37 = 0;
        object_ptr->u8_39 = 0;
        object_ptr->u8_3a = 0;
        object_ptr->u8_3b = 0;
        object_ptr->u8_3c = 0;
        object_ptr->u8_3d = 0;
        object_ptr->u16_40 = 0x1000;
        if (value9 < 0)
        {
          GT_STORE_P(object_ptr->voidptr_2084 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) (((void *) object_ptr) + 0x83))) & 0xffffffc0)));
          object_ptr->u32_2088 = 0x2000;
          object_ptr->u32_208c = 0xffffffff;
        }
        else
        {
          FUN_5988_002d64d8(value9);
          object_ptr->s32_208c = value9;
          fn_str_alignbuf_087e_002d6644(value9, 0x40, 0x40);
          aux_ptr = (void *) FUN_002d66e8(value9);
          GT_STORE_P(object_ptr->ptr_2084 , (void *) aux_ptr);
          aux_ptr = (void *) FUN_002d6718(value9);
          GT_STORE_P(object_ptr->ptr_2088 , (void *) aux_ptr);
        }
        object_ptr->u32_209c = 0;
        object_ptr->u32_2098 = data_word;
        object_ptr->u32_60a8 = 0;
        object_ptr->u32_60ac = 0;
        object_ptr->u16_60a4 = 0x1000;
        object_ptr->u8_38 = 1;
        object_ptr->u32_2090 = 0;
        object_ptr->u32_2094 = 0;
        object_ptr->u16_60a6 = 0;
        sceKernelSignalSema_00476a08(object_ptr->u32_18, 1);
        return object_ptr->u32_4;
      }
      object_ptr = ((void *) object_ptr) + 0x60b0;
    }
    while (((s32) offset) < ((s32) gen_data_0053df4c));
  }
  if ((gen_data_004dbb3c & 1) != 0)
  {
    fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0x975, gen_str_0048e320);
  }
  return 0xffffffff;
}
