/* GT PSP EBOOT 0x00287410 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00287410(GenObj_26_d_arg0_f809e4 *value, u8 *object2, u32 value3, GenObj_26_d_arg3_e61ae2 *object4)
{
  GenFrame_00287410 frame;
  GenObj_26_d_00287410_ptr *entry;
  u32 result;
  u32 result2;
  u64 result3;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_d_00287410_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004adbe8);
  }
  GT_LOAD_FN(GenVfn_00287410_1, GT_LOAD_P(GenVt_00287410_ptr, entry->f_0)->f_58)(entry);
  entry = GT_LOAD_P(GenObj_26_d_00287410_ptr, object4->f_0);
  result = value->f_18;
  result2 = value->f_1c;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004adbe8);
  }
  result3 = GT_LOAD_FN(GenVfn_00287410_1, GT_LOAD_P(GenVt_00287410_ptr, entry->f_0)->f_58)(entry);
  gen_26_d_new_double(frame.f_30, gen_callee_0036d720(result, result2, (s32) result3, (s32) (((u64) result3) >> 0x20)));
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee_002579ec(frame.f_30);
}
