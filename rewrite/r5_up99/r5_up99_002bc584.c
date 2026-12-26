/* GT PSP EBOOT 0x002bc584 - leaf helper */
#include "r5_up99.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r5_up99_002bc584(GenObj_up99_arg0_b7a5c0 *value, void *value2, s32 value3_word)
{
  s8 value3 = (s8) value3_word;
  GenFrame_002bc584 frame;
  u32 result;
  GenObj_up99_002bc584_ptr *entry;
  entry = GT_LOAD_P(GenObj_up99_002bc584_ptr, value->f_18);
  frame.f_1c = GT_LOAD_P(GenObj_up99_GenObjNest_002bc584_1, entry->f_14)->f_c;
  if (value3 == '\0')
  {
    GT_STORE_P(frame.f_20 , value2);
    result = gen_callee_ea30b7_00308650(entry->f_0, &frame.f_20);
    value->f_1c = result;
  }
  else
  {
    result = gen_callee_81414d_0031154c(entry->f_0, value2, frame.f_1c);
    value->f_1c = result;
  }
  return (~value->f_1c) >> 0x1f;
}
