/* GT PSP EBOOT 0x0044c034 - leaf helper */
#include "r8u_t23.h"

void r8u_t23_0044c034(u32 value, u32 value2, u32 value3, GenFp_0044c034_object4 object4)
{
  u64 word;
  u16 *buf;
  u16 *end;
  u16 *p;
  s32 size;
  s32 offset;
  u32 offset2;
  s32 offset3;
  s32 state;
  float fvalue;
  u16 flag16;
  u8 flag8;
  u8 flag40;
  state = ((s32) value2) - 1;
  buf = 0;
  size = 0;
  if (state != 0)
  {
    size = state * 2;
    buf = (u16 *) gen_callee_00331da0((u32) size);
  }
  end = buf + state;
  flag16 = 0;
  flag8 = 0;
  gen_callee_0044bd44(buf, (u32) state, &flag16, &flag8);
  end = buf + state;
  if (state != 0)
  {
    offset = size;
    offset3 = 0;
    offset2 = value2;
    do
    {
      offset = offset + (-2);
      p = buf + (offset / 2);
      fvalue = gen_callee_0031af70(value3);
      offset3 = offset3 + 1;
      word = (u64) offset2;
      offset2 = offset2 - 1;
      *p = (s16) gt_fpu_trunc_w(gt_fpu_mul(fvalue, (float) word));
    }
    while (state != offset3);
  }
  offset = 0;
  if (1 < value2)
  {
    p = buf;
    offset2 = 1;
    while (1)
    {
      (*object4)(value, offset2, *p);
      offset = offset + 2;
      if (value2 == (offset2 + 1))
        break;
      p = buf + (offset / 2);
      offset2 = offset2 + 1;
    }

  }
  gen_callee_0044bc40(buf, end, &flag40);
  if (buf != 0)
  {
    gen_callee2_00331254(buf);
  }
  return;
}

