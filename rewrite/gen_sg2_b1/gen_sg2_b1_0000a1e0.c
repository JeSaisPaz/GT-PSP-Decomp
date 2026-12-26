/* GT PSP EBOOT 0x0000a1e0 - leaf helper */
#include "gen_sg2_b1.h"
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

void gen_sg2_b1_0000a1e0(GenObj_sg2_b1_arg0_f872c1 *value, GenObj_sg2_b1_arg1_eaf14e *value2)
{
  GenFrame_0000a1e0 frame;
  s16 word;
  s32 offset;
  GenObj_sg2_b1_0000a1e0_tmp2 *entry;
  s32 offset2;
  GenObj_sg2_b1_0000a1e0_tmp4 *entry2;
  s16 *handle;
  s32 offset3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  s32 state;
  entry2 = GT_LOAD_P(GenObj_sg2_b1_0000a1e0_tmp4, value->f_9c);
  frame.f_50 = gen_callee_7dd9f7_0008f684(GT_LOAD_P(void, value->f_4), 0);
  offset3 = (s32) value2->f_4;
  state = offset3 << 1;
  offset = gen_callee_0b0e40_001d9c94(entry2);
  if (state != offset)
  {
    entry2->f_e8 = 6;
    gen_callee_10835e_001da054(entry2, state);
    gen_callee_f72089_001da1bc(entry2, state);
  }
  if ((-1) < (offset3 + (-1)))
  {
    handle = (void *) ((u8 *) (((u8 *) (((void *) value2) + ((offset3 + (-1)) * 2))) + 0x558));
    GT_STORE_P(frame.f_4c , ((void *) value) + 0x248);
    offset = 0;
    fvalue3 = 5.0f;
    word = *handle;
    while (1)
    {
      offset2 = (s32) word;
      entry = ((void *) value2) + (offset2 * 8);
      frame.f_58 = entry->f_228c;
      frame.f_5c = entry->f_2288;
      fvalue2 = (float) ((*((s8 *) (((void *) value2) + offset2))) == '\x01');
      fvalue = 0.0f;
      state = offset << 1;
      handle = (s16 *) (((u8 *) handle) + (-2));
      gen_callee_251bfd_00346d64(&frame.f_5c, GT_LOAD_P(void, frame.f_4c), &frame.f_5c);
      offset = offset + 1;
      if (frame.f_50 == offset2)
      {
        GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0000a1e0_1, value->f_a0)->f_e0 = (GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0000a1e0_1, value->f_a0)->f_e0 & 0xffffbfff) | (((u32) (fvalue < fvalue2)) << 0xe);
        frame.f_60 = GenSubF(frame.f_5c, fvalue3);
        gen_callee_aab998_001669c4(GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0000a1e0_1, value->f_a0), &frame.f_60, 0, 0, 0);
        frame.f_60 = GenSubF(frame.f_58, fvalue3);
        gen_callee_cb902d_001669c4(GT_LOAD_P(GenObj_sg2_b1_GenObjNest_0000a1e0_1, value->f_a0), 0, &frame.f_60, 0, 0);
        fvalue2 = fvalue;
      }
      gen_callee_7afcba_001d7078(0, 0, fvalue2, fvalue2, entry2, state);
      gen_callee_b8a0c3_001d6ea0(GenSubF(frame.f_5c, 3.0f), GenSubF(frame.f_58, 3.0f), GenBitsF32((u32) 0x40c00000), GenBitsF32((u32) 0x40c00000), entry2, state);
      if (offset3 == offset)
        break;
      word = *handle;
    }

  }
  entry2->f_e0 = entry2->f_e0 | 0x4000;
  return;
}
