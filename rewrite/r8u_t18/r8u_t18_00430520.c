/* GT PSP EBOOT 0x00430520 - leaf helper */
#include "r8u_t18.h"

u32 r8u_t18_00430520(u32 value, u32 value2, GenObj_t18_arg2_b1527a *object3)
{
  GenFrame_00430520 frame;
  GenObj_t18_00430520_ptr *entry;
  (void) value;
  entry = GT_LOAD_P(GenObj_t18_00430520_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004af0b8);
  }
  GT_LOAD_FN(GenVfn_00430520_1, GT_LOAD_P(GenVt_00430520_ptr, entry->f_0)->f_f0)(frame.f_1c, entry);
  gen_callee_00257a78(frame.f_20, frame.f_1c);
  gen_callee_00430248(value2, frame.f_20);
  gen_callee_002579ec(frame.f_20);
  return gen_callee_002579ec(frame.f_1c);
}
