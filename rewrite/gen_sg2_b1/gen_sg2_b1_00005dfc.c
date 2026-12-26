/* GT PSP EBOOT 0x00005dfc - leaf helper */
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

void gen_sg2_b1_00005dfc(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00005dfc frame;
  GenObj_sg2_b1_00005dfc_ptr *entry;
  gen_callee_4535f3_00005dbc(frame.f_20, object2);
  gen_callee_3403e7_002579ec(frame.f_20);
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_00005dfc_ptr, frame.f_20[0])->f_118_ptr1);
  if (entry->f_0 != 0)
  {
    gen_callee_15308f_0005b3ac(GT_LOAD_P(void, entry->f_0_ptr), 0);
  }
  entry->f_4 = 0;
  entry->f_0 = 0;
  return;
}
