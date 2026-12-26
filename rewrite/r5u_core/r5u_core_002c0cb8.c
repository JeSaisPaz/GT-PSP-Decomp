/* GT PSP EBOOT 0x002c0cb8 - leaf helper */
#include "r5u_core.h"

s32 r5u_core_002c0cb8(u32 value, R5uObj_002c0cb8_object2 *object2, u32 value3, s32 value4, u8 *object5)
{
  R5uFrame_002c0cb8 frame;
  R5uObj_002c0cb8_tmp *info;
  s32 info_status;
  s64 seek_result;
  s32 read_count;
  u32 state2;
  s32 state3;
  if (object5 != 0)
  {
    *object5 = 0;
  }
  frame.f_30 = 0;
  state3 = -1;
  frame.f_2c = 0;
  frame.f_28[0] = 0;
  info_status = sceMp3GetInfoToAddStreamData(value, &frame.f_30, &frame.f_2c, frame.f_28);
  if (info_status >= 0)
  {
    if (frame.f_30 == 0)
    {
      state3 = 0;
    }
    else
      if (frame.f_2c == 0)
    {
      state3 = 0;
    }
    else
    {
      if (value3 <= frame.f_30)
      {
        if ((value4 + value3) <= frame.f_30)
        {
          return -1;
        }
        if ((frame.f_2c + frame.f_30) < value3)
        {
          return -1;
        }
        if ((value4 + value3) < (frame.f_2c + frame.f_30))
        {
          return -1;
        }
        info = GT_LOAD_FN(R5uVfn_002c0cb8_1, GT_LOAD_P(R5uVt_002c0cb8_object2, object2->f_0)->f_1c)(object2);
        if (((s32) frame.f_28[0]) >= 0)
        {
          state2 = ((s32) frame.f_28[0]) >> 0x1f;
          if (info->f_bc <= state2)
          {
            if (state2 != info->f_bc)
            {
              return -1;
            }
            if (info->f_b8 <= frame.f_28[0])
            {
              return -1;
            }
          }
          if (frame.f_2c < 1)
          {
            return 0;
          }
          seek_result = GT_LOAD_FN(R5uVfn_002c0cb8_2, GT_LOAD_P(R5uVt_002c0cb8_object2, object2->f_0)->f_14)(object2, 0, frame.f_28[0], state2);
          if (seek_result < 0)
          {
            return -1;
          }
          read_count = GT_LOAD_FN(R5uVfn_002c0cb8_3, GT_LOAD_P(R5uVt_002c0cb8_object2, object2->f_0)->f_10)(object2, frame.f_30, frame.f_2c);
          if (read_count >= 0)
          {
            if ((object5 != 0) && (read_count < frame.f_2c))
            {
              *object5 = 1;
            }
            if (read_count < 1)
            {
              return read_count;
            }
            state3 = sceMp3NotifyAddStreamData(value, read_count);
            if (state3 < 0)
            {
              return -1;
            }
            return read_count;
          }
        }
      }
      state3 = -1;
    }
  }
  return state3;
}
