/* GT PSP EBOOT 0x000133ac - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_000133ac(GenObj_front_arg0_c9b978 *object, GenObj_front_arg1_eaf14e *value2, s32 value3)
{
  GenFrame_000133ac frame;
  s16 word;
  GenObj_front_000133ac_tmp *entry;
  s32 offset;
  s16 *handle;
  GenObj_front_000133ac_tmp3 *entry2;
  s32 offset2;
  s32 result;
  s32 offset3;
  GenObj_front_000133ac_ptr2 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  entry3 = (void *) (&object->f_4);
  offset3 = (s32) value2->f_4;
  GT_LOAD_P(GenObj_front_000133ac_ptr2, object->f_4)->f_e0 = GT_LOAD_P(GenObj_front_000133ac_ptr2, object->f_4)->f_e0 & 0xffffbfff;
  entry2 = GT_LOAD_P(GenObj_front_000133ac_tmp3, object->f_0);
  entry2->f_e8 = 7;
  frame.f_50 = value3;
  gen_callee2_001da054(entry2, offset3 << 2);
  gen_callee2_001da1bc(entry2, offset3 << 2);
  if ((-1) < (offset3 + (-1)))
  {
    handle = ((void *) (((void *) value2) + ((offset3 + (-1)) * 2))) + 0x558;
    offset2 = 0;
    fvalue3 = 20.0f;
    word = *handle;
    while (1)
    {
      offset = (s32) word;
      fvalue = 0.0f;
      result = offset2 << 2;
      entry = ((void *) value2) + (offset * 8);
      offset2 = offset2 + 1;
      handle = ((void *) handle) + (-2);
      fvalue2 = 0.0f;
      if ((*((s8 *) (((void *) value2) + offset))) == '\x01')
      {
        fvalue2 = 16.0f;
      }
      frame.f_58 = entry->f_228c;
      frame.f_5c = entry->f_2288;
      gen_callee_00346d64(&frame.f_5c, gen_arru8_004dea04, &frame.f_5c);
      if (offset == frame.f_50)
      {
        GT_LOAD_P(GenObj_front_GenObjNest_000133ac_1, entry3->f_0)->f_e0 = (GT_LOAD_P(GenObj_front_GenObjNest_000133ac_1, entry3->f_0)->f_e0 & 0xffffbfff) | (((u32) (fvalue2 != fvalue)) << 0xe);
        frame.f_60 = frame.f_5c - fvalue3;
        gen_callee_001669c4(GT_LOAD_P(GenObj_front_GenObjNest_000133ac_1, entry3->f_0), &frame.f_60, 0, 0, 0);
        frame.f_60 = frame.f_58 - fvalue3;
        gen_callee2_001669c4(GT_LOAD_P(GenObj_front_GenObjNest_000133ac_1, entry3->f_0), 0, &frame.f_60, 0, 0);
        fvalue2 = fvalue;
      }
      gen_callee_001d6dcc(frame.f_5c - 8.0f, frame.f_58 - 8.0f, fvalue2, fvalue2, entry2, result);
      gen_callee_001d6fa4(0, 0, 1.0f, 1.0f, entry2, result);
      if (offset2 == offset3)
        break;
      word = *handle;
    }

  }
  return;
}
