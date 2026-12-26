/* GT PSP EBOOT 0x0005cc80 - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

s32 gen_sg2_b3_0005cc80(GenObj_sg2_b3_arg0_de6a90 *value, s32 value2, void *value3, s32 value4)
{
  GenFrame_0005cc80 frame;
  u8 word;
  u8 word2;
  u8 result;
  u8 word3;
  u8 *handle;
  GenObj_sg2_b3_0005cc80_tmp *entry;
  u32 result2;
  s32 state;
  u8 *handle2;
  GenObj_sg2_b3_0005cc80_tmp4 *entry2;
  void *handle3;
  GenObj_sg2_b3_0005cc80_tmp6 *entry3;
  s32 offset;
  u64 result3;
  entry3 = (GenObj_sg2_b3_0005cc80_tmp6 *) (((u8 *) (((void *) value) + (value2 * 0x50))) + 0x4120);
  gen_callee_282950_000a39ac(frame.f_e0, 0);
  handle = frame.f_90;
  do
  {
    handle2 = (u8 *) (((u8 *) handle) + 0x30);
    gen_callee_03ee26_00093b8c(handle);
    handle = handle2;
  }
  while (((u8 *) (((u8 *) frame.f_60) + 0x30)) != handle2);
  frame.f_d8 = 0;
  GT_STORE_P(frame.f_d4 , 0);
  frame.f_d0 = 0;
  frame.f_cf = 0;
  gen_callee_d16528_00062510(entry3->f_44, entry3->f_48, frame.f_c8, frame.f_e0, frame.f_90);
  if (value3 != 0)
  {
    gen_callee_cd71ef_000a2c18(frame.f_e0, value3);
  }
  if (entry3->f_18 == '\0')
  {
    frame.f_bd = (s8) entry3->f_24_u32;
    entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_0005cc80_tmp4, value->f_3f50)->f_0_ptr1) + (entry3->f_1e * 0x188);
    handle = ((void *) entry2) + 0x44;
    entry = (void *) entry3;
    offset = 0;
    do
    {
      word2 = *handle;
      state = offset + 1;
      frame.f_a8[offset] = word2;
      handle = (u8 *) (((u8 *) handle) + 4);
      entry->f_4 = word2;
      entry = ((void *) entry) + 1;
      offset = state;
    }
    while (state != 2);
    gen_callee_5c19d4_00059d1c(entry2, frame.f_e0);
    entry2->f_15 = 0;
  }
  else
  {
    handle = frame.f_a8;
    entry3->f_24 = (s32) frame.f_bd;
    entry = (void *) entry3;
    while (1)
    {
      handle = (u8 *) (((u8 *) handle) + 1);
      entry->f_4 = frame.f_a8[0];
      entry = ((void *) entry) + 1;
      if (handle == ((u8 *) (((u8 *) frame.f_a8) + 2)))
        break;
      frame.f_a8[0] = *handle;
    }

  }
  frame.f_c0 = 1;
  frame.f_c4 = 0;
  if (value4 == (-1))
  {
    gen_callee_dc7019_000621b8(entry3->f_44, entry3->f_48, frame.f_c8, frame.f_e0, (s32) frame.f_be, frame.f_90);
    result = gen_callee_749262_0005b77c(value, value2);
    entry3->f_1b_u8 = result;
    entry = gen_callee_f35041_000a1928(frame.f_e0);
    word3 = 0;
    if ((entry != 0) && ((word3 = 1, ((s8) (GT_LOAD_P(GenObj_sg2_b3_0005cc80_tmp, value->f_5ac)->f_638 << 7)) < '\0')))
    {
      word3 = 0;
    }
    entry3->f_1b_u8 = result & word3;
  }
  else
  {
    entry3->f_1b_u8 = 0;
  }
  frame.f_d8 = entry3->f_28;
  result2 = 2;
  if (entry3->f_1b == '\0')
  {
    result2 = 0;
  }
  gen_callee_3d2993_000a1974(frame.f_e0, result2);
  offset = 0;
  gen_callee_8c0e22_000a1990(frame.f_e0, entry3->f_18_u8);
  GT_STORE_P(frame.f_d4 , frame.f_e0);
  entry = gen_callee_93d6ce_0009e6e0(value->f_5b0, value2, &frame.f_d8);
  if (entry != 0)
  {
    handle3 = GT_LOAD_P(GenObj_sg2_b3_0005cc80_tmp, value->f_5ac);
    result2 = gen_callee_a8c07d_000a1928(frame.f_e0);
    offset = gen_callee_a2b0b6_000d3b04(handle3, value2, entry, result2);
    if (offset == 0)
    {
      gen_callee_6db05e_0009e3ec(value->f_5b0, value2);
    }
    else
    {
      entry = gen_callee_f35041_000a1928(frame.f_e0);
      if (((entry != 0) && ((entry = gen_callee_9c1a33_000d8858(GT_LOAD_P(GenObj_sg2_b3_0005cc80_tmp, value->f_5ac), value2), entry == 0))) && (value4 == (-1)))
      {
        entry3->f_1c = 1;
      }
      result3 = gen_callee_31690e_000a1ee0(frame.f_e0);
      entry3->f_30 = result3;
      entry3->f_1a = 1;
      entry = gen_callee_fcf688_000d60bc(GT_LOAD_P(GenObj_sg2_b3_0005cc80_tmp, value->f_5ac));
      if (entry != 0)
      {
        gen_callee_1079c9_000869b8((u8 *) (((u8 *) (((void *) value) + (value->f_3e78 * 0x1c38))) + 0x608), value2, ((void *) entry3) + 6, 0, *((u32 *) (((void *) entry3) + 0x30)), *((u32 *) (((void *) entry3) + 0x34)), 0);
      }
      gen_callee_cd3798_0005baa4(value, value2, value4);
    }
  }
  handle = frame.f_60;
  do
  {
    gen_callee_dce70a_000938b4(handle);
    word = handle != frame.f_90;
    handle = (u8 *) (((u8 *) handle) + (-0x30));
  }
  while (word);
  gen_callee_7ab1f8_000a3548(frame.f_e0);
  return offset;
}
