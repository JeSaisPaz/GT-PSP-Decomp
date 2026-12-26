/* GT PSP EBOOT 0x0008b3e8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008b3e8(u32 value, u32 value2, void *value3, s32 value4)
{
  s32 offset;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  s32 offset5;
  s32 offset6;
  s32 offset7;
  s32 offset8;
  s32 offset9;
  s32 offset10;
  s32 offset11;
  s32 offset12;
  s32 offset13;
  (void) value;
  offset = gen_callee_4bd043_000d6160(value2);
  offset2 = gen_callee_7634df_000d6aa4(value2);
  offset3 = gen_callee_6ef94b_000d0800();
  offset4 = gen_callee_7a0cb8_0008b390();
  offset5 = gen_callee_f6fbeb_00090020();
  offset6 = gen_callee_46c8f2_0008fdbc(value3);
  offset7 = gen_callee_624a2f_0009d978();
  offset8 = gen_callee_97c4b2_000a2c78();
  offset9 = gen_callee_cf9b5a_0009d954();
  offset10 = gen_callee_82ff9b_000cc6a4();
  offset11 = gen_callee_96108b_00094874(offset);
  offset12 = gen_callee_575e13_000935c8();
  offset13 = gen_callee_3696bf_00094230();
  return (((((((((((((offset + value4) * 2) + offset2) * 0x10) + offset3) + offset4) + offset5) + offset6) + offset7) + (offset * ((offset10 + offset8) + offset9))) + offset11) + (offset2 * (offset12 + offset13))) + 0x1a7U) & 0xfffffff0;
}
