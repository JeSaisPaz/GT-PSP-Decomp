/* GT PSP EBOOT 0x0044c1e0 - leaf helper */
#include "r8u_t23.h"

void r8u_t23_0044c1e0(u32 value, u32 value2, u32 value3, GenFp_0044c1e0_object4 object4, GenObj_t23_arg4_cd63f9 *object5)
{
  u64 word;
  u16 *buf;
  u16 *end;
  u16 *p;
  s32 size;
  s32 offset;
  u32 result;
  u32 offset2;
  s32 offset3;
  u32 offset4;
  u32 offset5;
  u32 state;
  s32 state2;
  float fvalue;
  u16 flag16;
  u8 flag8;
  u8 flag40;
  state = object5->f_0;
  offset5 = object5->f_4;
  if (state <= value2)
  {
    value2 = value2 - offset5;
  }
  state2 = ((s32) value2) - 1;
  buf = 0;
  size = 0;
  if (state2 != 0)
  {
    size = state2 * 2;
    buf = (u16 *) gen_callee_00331da0((u32) size);
  }
  end = buf + state2;
  flag16 = 0;
  flag8 = 0;
  gen_callee_0044bd44(buf, (u32) state2, &flag16, &flag8);
  end = buf + state2;
  if (state2 != 0)
  {
    offset = size;
    offset3 = 0;
    offset4 = value2;
    do
    {
      offset = offset + (-2);
      p = buf + (offset / 2);
      offset3 = offset3 + 1;
      fvalue = gen_callee_0031af70(value3);
      word = (u64) offset4;
      offset4 = offset4 - 1;
      *p = (s16) gt_fpu_trunc_w(gt_fpu_mul(fvalue, (float) word));
    }
    while (state2 != offset3);
  }
  offset4 = 1;
  offset = 0;
  if (1 < value2)
  {
    do
    {
      offset2 = (u32) buf[offset / 2];
      result = offset4 + offset5;
      if (offset4 < state)
      {
        result = offset4;
      }
      if (state <= offset2)
      {
        offset2 = offset2 + offset5;
      }
      offset4 = offset4 + 1;
      (*object4)(value, result, offset2);
      offset = offset + 2;
    }
    while (value2 != offset4);
  }
  gen_callee_0044bc40(buf, end, &flag40);
  if (buf != 0)
  {
    gen_callee2_00331254(buf);
  }
  return;
}

