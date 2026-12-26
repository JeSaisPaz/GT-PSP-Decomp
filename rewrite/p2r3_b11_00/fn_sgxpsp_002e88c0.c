/* GT PSP EBOOT 0x002e88c0 - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_sgxpsp_002e88c0(s32 value, s32 value2, s32 value3)
{
  Frame_002e88c0 frame;
  LocalView_p2r3_b11_00_002e88c0_ptr *object_ptr;
  s32 offset;
  LocalView_p2r3_b11_00_002e88c0_ptr2 *item_ptr;
  s32 state;
  u32 result;
  s8 *aux_ptr;
  LocalView_p2r3_b11_00_002e88c0_ptr4 *node_ptr;
  s32 delta;
  gen_data_0053df44 = -1;
  if ((value2 != 2) && (value3 != 2))
  {
    offset = sceAtracReinit_00476b20(value2, value3);
    if (offset < 0)
    {
      if ((gen_data_004dbb3c & 1) != 0)
      {
        fn_str_s_s_d_s_ef5f_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0x704, gen_str_0048e228, offset, value2, value3);
      }
      goto label_1;
    }
    if ((gen_data_004dbb3c & 4) != 0)
    {
      FUN_2d65_002d4464(gen_str_0048e10c, value2, value3);
    }
  }
  gen_data_0053df4c = value;
  gen_data_0053df50 = value2;
  gen_data_0053df54 = value3;
  GT_STORE_P(gen_ptr_0053df48 , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(value * 0x60b0, 1));
  if (GT_LOAD_P(void, gen_ptr_0053df48) != 0)
  {
    gen_data_0053df44 = sceKernelCreateSema_00476998(gen_str_0048e13c, 0, 1, 1, 0);
    if ((-1) < gen_data_0053df44)
    {
      offset = 0;
      if (0 < ((s32) gen_data_0053df4c))
      {
        delta = 0;
        do
        {
          item_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053df48)) + delta);
          item_ptr->u32_4 = offset;
          offset = offset + 1;
          delta = delta + 0x60b0;
          item_ptr->u32_10 = 1;
          item_ptr->u32_2c = 0xffffffff;
          item_ptr->u32_18 = 0xffffffff;
          item_ptr->u32_1c = 0xffffffff;
          item_ptr->u32_14 = 0xffffffff;
          GT_STORE_P(frame.slot_40[0] , item_ptr);
          state = sceKernelCreateSema_00476998(gen_str_0048e164, 0, 0, 1, 0);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0]);
          item_ptr->u32_18 = state;
          if (state < 0)
          {
            if ((gen_data_004dbb3c & 1) != 0)
            {
              aux_ptr = (void *) gen_str_0048e1e8;
              result = 0x738;
              label_2:
              fn_str_s_s_d_s_d5b3_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, result, aux_ptr);

            }
            label_3:
            if (((s32) ((u32 *) GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0]))[5]) < 0)
            {
              offset = ((u32 *) GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0]))[7];
            }
            else
            {
              sceKernelDeleteThread_00476aa0(GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0])->u32_14);
              offset = ((u32 *) GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0]))[7];
            }

            if (offset < 0)
            {
              offset = ((u32 *) GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0]))[6];
            }
            else
            {
              sceKernelDeleteSema_004769e0(offset);
              offset = ((u32 *) GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0]))[6];
            }
            if ((-1) < offset)
            {
              sceKernelDeleteSema_004769e0(offset);
            }
            goto label_1;
          }
          state = sceKernelCreateSema_00476998(gen_str_0048e178, 0, 1, 1, 0);
          item_ptr = GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0]);
          object_ptr->u32_1c = state;
          if (state < 0)
          {
            if ((gen_data_004dbb3c & 1) != 0)
            {
              aux_ptr = (void *) gen_str_0048e1c8;
              result = 0x743;
              goto label_2;
            }
            goto label_3;
          }
          state = sceKernelCreateThread_00476a18(gen_str_0048e154, gt_u32_from_ptr((const void *)gen_func_002e90ac), gen_data_0053df3c, gen_data_0053df40, 0, 0);
          item_ptr->u32_14 = state;
          if (state < 0)
          {
            if ((gen_data_004dbb3c & 1) != 0)
            {
              aux_ptr = (void *) gen_str_0048e1a8;
              result = 0x751;
              goto label_2;
            }
            goto label_3;
          }
          state = sceKernelStartThread_004769d0(((u32 *) GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0]))[5], 4, frame.slot_40);
          if (state < 0)
          {
            if ((gen_data_004dbb3c & 1) != 0)
            {
              aux_ptr = (void *) gen_str_0048e18c;
              result = 0x757;
              goto label_2;
            }
            goto label_3;
          }
          GT_LOAD_P(LocalView_p2r3_b11_00_002e88c0_ptr2, frame.slot_40[0])->u32_0 = 1;
        }
        while (((s32) offset) < ((s32) gen_data_0053df4c));
      }
      gen_data_0053df34 = 1;
      return 1;
    }
    if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0x71d, gen_str_0048e208);
    }
  }
  label_1:
  if (GT_LOAD_P(void, gen_ptr_0053df48) != 0)
  {
    offset = 0;
    if (0 < ((s32) gen_data_0053df4c))
    {
      delta = 0;
      do
      {
        offset = offset + 1;
        node_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053df48)) + delta);
        delta = delta + 0x60b0;
        if (node_ptr->s32_0 != 0)
        {
          if ((-1) < node_ptr->s32_14)
          {
            sceKernelDeleteThread_00476aa0(node_ptr->s32_14);
          }
          if ((-1) < node_ptr->s32_1c)
          {
            sceKernelDeleteSema_004769e0(node_ptr->s32_1c);
          }
          if ((-1) < node_ptr->s32_18)
          {
            sceKernelDeleteSema_004769e0(node_ptr->s32_18);
          }
        }
      }
      while (((s32) offset) < ((s32) gen_data_0053df4c));
    }
    FUN_1eba_002d45c8(GT_LOAD_P(void, gen_ptr_0053df48));
  }

  if ((-1) < gen_data_0053df44)
  {
    sceKernelDeleteSema_004769e0(gen_data_0053df44);
  }
  return 0;
}
