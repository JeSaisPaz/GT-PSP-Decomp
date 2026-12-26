/* GT PSP EBOOT 0x00287858 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00287858(GenObj_26_d_arg0_f809e4 *value, u8 *object2, u32 value3, GenObj_26_d_arg3_3e5acf *object4)
{
  GenFrame_00287858 frame;
  s32 state;
  GenObj_26_d_00287858_ptr *entry;
  u32 result;
  u32 result2;
  u64 result3;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_d_00287858_ptr, object4->f_0);
  result = value->f_18;
  result2 = value->f_1c;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004adbe8);
  }
  result3 = GT_LOAD_FN(GenVfn_00287858_1, GT_LOAD_P(GenVt_00287858_ptr, entry->f_0)->f_58)(entry);
  state = gen_callee_0036db30(result, result2, (s32) result3, (s32) (((u64) result3) >> 0x20));
  gen_callee2_00293a6c(frame.f_30, (-1) < state);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee_002579ec(frame.f_30);
}
