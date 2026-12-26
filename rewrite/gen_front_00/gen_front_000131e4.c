/* GT PSP EBOOT 0x000131e4 - leaf helper */
#include "gen_front_00.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_000131e4(u32 value)
{
  GenFrame_000131e4 frame;
  s32 *handle;
  s32 word;
  s32 word2;
  s32 word3;
  GenObj_front_000131e4_ptr2 *entry;
  GenObj_front_000131e4_ptr3 *entry2;
  s32 *handle2;
  float fvalue;
  gen_callee_0030c170(frame.f_70, value, frame.f_e8, 0x38, 1);
  handle = frame.f_128;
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
  if (frame.f_128[0] == 0)
  {
    gen_callee_000f7ad4(frame.f_e8);
    fvalue = gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_d4));
    gen_callee_00363c24(frame.f_c4 * 0.017453292f, &frame.f_130, &frame.f_12c);
    gen_fdata_004dea04 = frame.f_c8 * frame.f_12c;
    gen_fdata_004dea08 = frame.f_c8 * frame.f_130;
    gen_data_004dea10 = -gen_fdata_004dea08;
    gen_fdata_004dea20 = (fvalue * 0.5f) - ((frame.f_d0 * gen_fdata_004dea08) + (frame.f_cc * gen_fdata_004dea04));
    gen_fdata_004dea1c = ((gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.f_d8))) * 0.5f) - ((frame.f_d0 * gen_fdata_004dea04) - (frame.f_cc * gen_fdata_004dea08));
    gen_data_004dea24 = 0;
    gen_data_004dea0c = 0;
    gen_data_004dea18 = 0;
    gen_fdata_004dea14 = gen_fdata_004dea04;
  }
  return;
}
