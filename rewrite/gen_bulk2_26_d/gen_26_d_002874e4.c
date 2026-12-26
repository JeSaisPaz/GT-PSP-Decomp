/* GT PSP EBOOT 0x002874e4 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_002874e4(GenObj_26_d_arg0_f809e4 *value, u8 *object2, u32 value3, GenObj_26_d_arg3_30ce99 *object4)
{
  GenFrame_002874e4 frame;
  GenObj_26_d_002874e4_ptr *entry;
  float fvalue;
  float fvalue2;
  u64 result3;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_d_002874e4_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004adbe8);
  }
  GT_LOAD_FN(GenVfn_002874e4_1, GT_LOAD_P(GenVt_002874e4_ptr, entry->f_0)->f_58)(entry);
  fvalue = gen_callee_0036dec8(value->f_18, value->f_1c);
  entry = GT_LOAD_P(GenObj_26_d_002874e4_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004adbe8);
  }
  result3 = GT_LOAD_FN(GenVfn_002874e4_1, GT_LOAD_P(GenVt_002874e4_ptr, entry->f_0)->f_58)(entry);
  fvalue2 = gen_callee_0036dec8((s32) result3, (s32) (((u64) result3) >> 0x20));
  gen_26_d_new_double(frame.f_40, gen_callee_0036cf28(gen_callee_0036328c(fvalue, fvalue2)));
  if (((void *) object2) != frame.f_40)
  {
    gen_callee_00257ad8(object2, frame.f_40[0]);
  }
  return gen_callee_002579ec(frame.f_40);
}
