/* GT PSP EBOOT 0x0037df40 - leaf helper */
#include "gen_bulk2_33_j.h"

GenObj_33_j_0037df40_tmp *gen_33_j_0037df40(u32 value, u32 value2, u32 value3, u32 value4, s32 *object5, s32 *object6)
{
  GenFrame_0037df40 frame;
  GenObj_33_j_0037df40_tmp *entry;
  u32 offset;
  s32 offset2;
  u32 result;
  s32 offset3;
  u32 offset4;
  (void) value2;
  entry = gen_callee_0037e260(value, 1);
  frame.f_2c[0] = value4 & 0xfffff;
  offset4 = (value4 & 0x7fffffff) >> 0x14;
  if (offset4 != 0)
  {
    frame.f_2c[0] = frame.f_2c[0] | 0x100000;
  }
  if (value3 == 0)
  {
    offset3 = gen_callee_0037d5e4(frame.f_2c);
    offset = offset3 + 0x20;
    entry->f_10_u32 = 1;
    offset3 = 1;
    entry->f_14 = frame.f_2c[0];
  }
  else
  {
    frame.f_30 = value3;
    offset = gen_callee_0037d5e4(&frame.f_30);
    if (offset == 0)
    {
      offset3 = 2;
      entry->f_14 = frame.f_30;
      if (frame.f_2c[0] == 0)
      {
        offset3 = 1;
      }
      entry->f_18 = frame.f_2c[0];
      entry->f_10 = offset3;
    }
    else
    {
      entry->f_14 = (frame.f_2c[0] << ((-offset) & 0x1f)) | frame.f_30;
      offset3 = 2;
      frame.f_2c[0] = frame.f_2c[0] >> (offset & 0x1f);
      if (frame.f_2c[0] == 0)
      {
        offset3 = 1;
      }
      entry->f_10 = offset3;
      entry->f_18 = frame.f_2c[0];
    }
  }
  if (offset4 == 0)
  {
    result = *((u32 *) (((void *) (((void *) entry) + (offset3 * 4))) + 0x10));
    *object5 = offset - 0x432;
    offset2 = gen_callee_0037d5dc(result);
    *object6 = (offset3 * 0x20) - offset2;
    return entry;
  }
  *object5 = (offset + offset4) + (-0x433);
  *object6 = 0x35 - offset;
  return entry;
}
