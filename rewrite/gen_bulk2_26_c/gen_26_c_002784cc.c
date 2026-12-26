/* GT PSP EBOOT 0x002784cc - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_002784cc(u32 value, void *value2, GenObj_26_c_arg2_2a472f *object3)
{
  GenFrame_002784cc frame;
  GenObj_26_c_002784cc_ptr *entry;
  gen_callee_00272aa0(gt_ptr_from_u32(value));
  entry = GT_LOAD_P(GenObj_26_c_002784cc_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad350);
  }
  GT_LOAD_FN(GenVfn_002784cc_1, GT_LOAD_P(GenVt_002784cc_ptr, entry->f_0)->f_5c)(frame.f_20, entry);
  gen_callee_00277fd0(value2, value, frame.f_20);
  gen_callee_00265d68(frame.f_20);
  return value;
}
