/* GT PSP EBOOT 0x0032536c - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_0032536c(s32 *object, GenObj_2c_p_arg1_34a840 *object2)
{
  GenFrame_0032536c frame;
  u32 offset;
  s32 offset2;
  s32 *cursor;
  s32 offset3;
  u32 *handle;
  u32 offset4;
  u32 offset5;
  u32 offset6;
  u32 *cursor2;
  u32 offset7;
  u32 offset8;
  u32 offset9;
  u32 offset10;
  u32 offset11;
  u32 offset12;
  u32 offset13;
  u32 offset14;
  u32 offset15;
  u32 offset16;
  u32 offset17;
  handle = frame.f_a0;
  cursor2 = frame.f_a0;
  cursor = object;
  do
  {
    *handle = *cursor;
    handle = handle + 1;
    cursor = cursor + 1;
  }
  while (((void *) frame.f_60) != handle);
  frame.f_34 = frame.f_a0[8];
  frame.f_60[0] = 10;
  do
  {
    offset9 = frame.f_a0[4] ^ (((frame.f_a0[0] + frame.f_a0[0xc]) >> 0x19) + ((frame.f_a0[0] + frame.f_a0[0xc]) * 0x80));
    offset7 = frame.f_a0[3] ^ (((frame.f_a0[0xf] + frame.f_a0[0xb]) >> 0x19) + ((frame.f_a0[0xf] + frame.f_a0[0xb]) * 0x80));
    offset6 = frame.f_a0[0xe] ^ (((frame.f_a0[10] + frame.f_a0[6]) >> 0x19) + ((frame.f_a0[10] + frame.f_a0[6]) * 0x80));
    frame.f_34 = frame.f_34 ^ (((offset9 + frame.f_a0[0]) >> 0x17) + ((offset9 + frame.f_a0[0]) * 0x200));
    offset8 = frame.f_a0[9] ^ (((frame.f_a0[5] + frame.f_a0[1]) >> 0x19) + ((frame.f_a0[5] + frame.f_a0[1]) * 0x80));
    offset13 = frame.f_a0[7] ^ (((offset7 + frame.f_a0[0xf]) >> 0x17) + ((offset7 + frame.f_a0[0xf]) * 0x200));
    offset17 = frame.f_a0[2] ^ (((offset6 + frame.f_a0[10]) >> 0x17) + ((offset6 + frame.f_a0[10]) * 0x200));
    offset12 = frame.f_a0[0xc] ^ (((frame.f_34 + offset9) >> 0x13) + ((frame.f_34 + offset9) * 0x2000));
    offset15 = frame.f_a0[0xd] ^ (((offset8 + frame.f_a0[5]) >> 0x17) + ((offset8 + frame.f_a0[5]) * 0x200));
    offset = offset12 + frame.f_34;
    offset11 = frame.f_a0[0xb] ^ (((offset13 + offset7) >> 0x13) + ((offset13 + offset7) * 0x2000));
    offset5 = offset11 + offset13;
    offset10 = frame.f_a0[0] ^ ((offset >> 0xe) + (offset * 0x40000));
    offset16 = frame.f_a0[6] ^ (((offset17 + offset6) >> 0x13) + ((offset17 + offset6) * 0x2000));
    offset4 = offset16 + offset17;
    offset14 = frame.f_a0[1] ^ (((offset15 + offset8) >> 0x13) + ((offset15 + offset8) * 0x2000));
    offset5 = frame.f_a0[0xf] ^ ((offset5 >> 0xe) + (offset5 * 0x40000));
    offset = offset14 + offset15;
    offset4 = frame.f_a0[10] ^ ((offset4 >> 0xe) + (offset4 * 0x40000));
    frame.f_a0[1] = offset14 ^ (((offset10 + offset7) >> 0x19) + ((offset10 + offset7) * 0x80));
    offset = frame.f_a0[5] ^ ((offset >> 0xe) + (offset * 0x40000));
    frame.f_a0[0xc] = offset12 ^ (((offset5 + offset6) >> 0x19) + ((offset5 + offset6) * 0x80));
    frame.f_a0[2] = offset17 ^ (((frame.f_a0[1] + offset10) >> 0x17) + ((frame.f_a0[1] + offset10) * 0x200));
    frame.f_a0[0xb] = offset11 ^ (((offset4 + offset8) >> 0x19) + ((offset4 + offset8) * 0x80));
    frame.f_a0[6] = offset16 ^ (((offset + offset9) >> 0x19) + ((offset + offset9) * 0x80));
    frame.f_a0[0xd] = offset15 ^ (((frame.f_a0[0xc] + offset5) >> 0x17) + ((frame.f_a0[0xc] + offset5) * 0x200));
    frame.f_34 = frame.f_34 ^ (((frame.f_a0[0xb] + offset4) >> 0x17) + ((frame.f_a0[0xb] + offset4) * 0x200));
    frame.f_a0[7] = offset13 ^ (((frame.f_a0[6] + offset) >> 0x17) + ((frame.f_a0[6] + offset) * 0x200));
    frame.f_a0[0xe] = offset6 ^ (((frame.f_a0[0xd] + frame.f_a0[0xc]) >> 0x13) + ((frame.f_a0[0xd] + frame.f_a0[0xc]) * 0x2000));
    frame.f_a0[3] = offset7 ^ (((frame.f_a0[2] + frame.f_a0[1]) >> 0x13) + ((frame.f_a0[2] + frame.f_a0[1]) * 0x2000));
    frame.f_a0[4] = offset9 ^ (((frame.f_a0[7] + frame.f_a0[6]) >> 0x13) + ((frame.f_a0[7] + frame.f_a0[6]) * 0x2000));
    frame.f_a0[9] = offset8 ^ (((frame.f_34 + frame.f_a0[0xb]) >> 0x13) + ((frame.f_34 + frame.f_a0[0xb]) * 0x2000));
    frame.f_60[0] = frame.f_60[0] + (-1);
    frame.f_a0[0] = offset10 ^ (((frame.f_a0[3] + frame.f_a0[2]) >> 0xe) + ((frame.f_a0[3] + frame.f_a0[2]) * 0x40000));
    frame.f_a0[5] = offset ^ (((frame.f_a0[4] + frame.f_a0[7]) >> 0xe) + ((frame.f_a0[4] + frame.f_a0[7]) * 0x40000));
    frame.f_a0[0xf] = offset5 ^ (((frame.f_a0[0xe] + frame.f_a0[0xd]) >> 0xe) + ((frame.f_a0[0xe] + frame.f_a0[0xd]) * 0x40000));
    frame.f_a0[10] = offset4 ^ (((frame.f_a0[9] + frame.f_34) >> 0xe) + ((frame.f_a0[9] + frame.f_34) * 0x40000));
  }
  while (frame.f_60[0] != 0);
  frame.f_a0[8] = frame.f_34;
  do
  {
    offset3 = *object;
    offset2 = *cursor2;
    cursor2 = cursor2 + 1;
    object = object + 1;
    offset2 = offset2 + offset3;
    object2->f_0 = (s8) offset2;
    object2->f_1 = (s8) (((u32) offset2) >> 8);
    object2->f_2 = (s8) (((u32) offset2) >> 0x10);
    object2->f_3 = (s8) (((u32) offset2) >> 0x18);
    object2 = ((void *) object2) + 4;
  }
  while (((void *) frame.f_60) != cursor2);
  return;
}
