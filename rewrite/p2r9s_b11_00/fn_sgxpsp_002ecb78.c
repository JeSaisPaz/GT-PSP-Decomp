/* GT PSP EBOOT 0x002ecb78 - leaf helper */
#include "p2r9s_b11_00.h"
s32 fn_sgxpsp_002ecb78(u32 value, s32 value2, s32 value3, s32 value4)
{
  LocalView_p2r9s_b11_00_002ecb78_tmp *object_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  u32 word;
  void *aux_ptr;
  s32 stride;
  object_ptr = (void *) fn_sgxpsp_002ebd90(value, gen_str_0048e6c4);
  stride = -1;
  if (object_ptr != 0)
  {
    offset = FUN_002ebcf0(object_ptr);
    stride = -1;
    if (offset != 0)
    {
      if (object_ptr->s8_11 == '\0')
      {
        if (value4 != 0)
        {
          if (object_ptr->s32_20 < value3)
          {
            FUN_002ebd48(object_ptr);
            if ((gen_data_004dbb3c & 1) == 0)
            {
              return -1;
            }
            fn_str_s_s_d_s_2351_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, (u8 *) ((__INTPTR_TYPE__) 0x1183), gen_str_0048e6cc, object_ptr->u32_20, value3);
            return -1;
          }
          if ((object_ptr->s32_20 - object_ptr->s32_24) < value3)
          {
            word = object_ptr->u32_8;
            while (sceKernelWaitEventFlag_00476a10(gen_data_0053e00c, 1 << (word & 0x1f), 0x20, 0, 0), (object_ptr->s32_20 - object_ptr->s32_24) < value3)
            {
              word = object_ptr->u32_8;
            }

          }
        }
        offset = fn_str_getfreesize_002ec978(value);
        stride = value3;
        if (offset <= value3)
        {
          stride = fn_str_getfreesize_002ec978(value);
        }
        offset = 0;
        if (0 < stride)
        {
          distance = object_ptr->s32_28;
          while (1)
          {
            aux_ptr = (void *) ((__INTPTR_TYPE__) (value2 + offset));
            delta = object_ptr->s32_20 - distance;
            if ((stride - offset) < delta)
            {
              delta = stride - offset;
            }
            offset = offset + delta;
            if (value2 != 0)
            {
              FUN_32b2_00375a88((void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_1c)) + distance), aux_ptr, delta);
            }
            sceKernelWaitSema_00476a20(gen_data_0053e008, 1, 0);
            if (object_ptr->s32_20 == 0)
            {
              GenTrap();
            }
            object_ptr->s32_24 = object_ptr->s32_24 + delta;
            object_ptr->s32_28 = GenSrem(object_ptr->s32_28 + delta, object_ptr->s32_20);
            sceKernelSignalSema_00476a08(gen_data_0053e008, 1);
            if (stride <= offset)
              break;
            distance = object_ptr->s32_28;
          }

        }
        FUN_002ebd48(object_ptr);
      }
      else
      {
        FUN_002ebd48(object_ptr);
        if ((gen_data_004dbb3c & 1) == 0)
        {
          stride = -1;
        }
        else
        {
          fn_str_s_s_d_s_68c5_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, (u8 *) ((__INTPTR_TYPE__) 0x1178), gen_str_0048e6ec, value);
          stride = -1;
        }
      }
    }
  }
  return stride;
}
