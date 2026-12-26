/* GT PSP EBOOT 0x00009e48 - leaf helper */
#include "gen_front_00.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00009e48(GenObj_front_arg0_1b4fb2 *value, u32 value2)
{
  GenFrame_00009e48 frame;
  s32 *handle;
  s32 word;
  s32 word2;
  s32 word3;
  GenObj_front_00009e48_ptr2 *entry;
  GenObj_front_00009e48_ptr3 *entry2;
  s32 *handle2;
  float fvalue;
  gen_callee_0030c170(frame.f_70, value2, frame.f_e0, 0x38, 1);
  handle = frame.f_120;
  handle2 = frame.f_70;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    word = entry2->f_4;
    word2 = entry2->f_8;
    word3 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle2 = ((void *) entry2) + 0x10;
    entry->f_4 = word;
    entry->f_8 = word2;
    entry->f_c = word3;
    handle = &entry->f_10;
  }
  while (handle2 != (frame.f_70 + 0xc));
  word = *handle2;
  word2 = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = word;
  entry->f_14 = word2;
  if (frame.f_120[0] == 0)
  {
    gen_callee_0016635c(value->f_98, 0, 0, frame.f_128, 0);
    gen_callee2_0016635c(value->f_98, 0, 0, 0, frame.f_128);
    fvalue = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_cc));
    gen_callee_00363c24(frame.f_bc * 0.017453292f, &frame.f_130, &frame.f_12c);
    frame.f_12c = frame.f_c0 * frame.f_12c;
    frame.f_c0 = frame.f_c0 * frame.f_130;
    value->f_248 = frame.f_12c;
    value->f_254 = -frame.f_c0;
    value->f_264 = (fvalue * 0.5f) - ((frame.f_c8 * frame.f_c0) + (frame.f_c4 * frame.f_12c));
    value->f_260 = ((gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_d0))) * 0.5f) - ((frame.f_c8 * frame.f_12c) - (frame.f_c4 * frame.f_c0));
    value->f_268 = 0;
    value->f_24c = frame.f_c0;
    value->f_258 = frame.f_12c;
    value->f_250 = 0;
    value->f_25c = 0;
  }
  return;
}
