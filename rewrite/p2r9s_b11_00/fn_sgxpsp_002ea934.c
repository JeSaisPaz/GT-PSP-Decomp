/* GT PSP EBOOT 0x002ea934 - leaf helper */
#include "p2r9s_b11_00.h"
void fn_sgxpsp_002ea934(u32 value, u32 *object2, u32 value3, s32 value4, s32 value5, s32 *object6)
{
  Frame_002ea934 frame;
  s32 offset;
  s32 delta;
  u32 result;
  s64 state;
  frame.slot_3c = (u32) (0 < value5);
  if ((*object6) == 0)
  {
    do
    {
      offset = FUN_002ea5a0(value);
      if (offset == 0)
      {
        result = *object2;
      }
      else
      {
        offset = fn_sgxpsp_002ea608();
        if (offset == 0)
        {
          return;
        }
        result = *object2;
      }
      state = sceIoLseek_00476880(result, (s64) (s32) value3, 0); /* SEEK_SET */
      offset = (s32) state;
      if ((-1) < state)
      {
        delta = 0;
        if (frame.slot_3c == 0)
        {
          offset = 0;
        }
        else
        {
          offset = value5;
          do
          {
            offset = sceIoRead_00476830(result, value4 + delta, offset);
            delta = delta + offset;
            if (offset < 0)
              goto label_1;
            offset = value5 - delta;
          }
          while (delta < value5);
          offset = delta;
        }
      }
      label_1:
      if (offset == value5)
      {
        return;
      }

      if ((gen_data_004dbb3c & 1) != 0)
      {
        fn_str_s_s_d_s_8548_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0xc28, gen_str_0048e524, value, offset);
      }
      if ((offset < 0) && ((offset = FUN_002ea5c8(value), offset != 0)))
      {
        fn_sgxpsp_002ea8c0(value, *object2, object6);
        sceKernelDelayThread_00476988(10000);
        result = *object2;
        *object2 = 0xffffffff;
        fn_sgxpsp_002ea744(value, object2, frame.slot_40, object6);
        if ((gen_data_004dbb3c & 4) != 0)
        {
          FUN_002d4464(gen_str_0048e510, result, *object2);
        }
      }
      else
      {
        FUN_002ea6e0(object6);
      }
    }
    while ((*object6) == 0);
  }
  return;
}
