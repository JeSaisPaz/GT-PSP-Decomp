/* GT PSP EBOOT 0x0009547c - leaf helper */
#include "gen_sg2_b5.h"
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

s32 gen_sg2_b5_0009547c(GenObj_sg2_b5_arg0_8c1e43 *value, u32 value2, void *value3)
{
  GenFrame_0009547c frame;
  GenObj_sg2_b5_0009547c_ptr *entry;
  s32 word;
  s32 state;
  (void) value2;
  entry = gen_callee_cc7602_000f4d58(GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) value) + 0xc))), value2);
  word = 0;
  state = 0;
  if ((entry != 0) && ((state = GT_LOAD_FN(GenVfn_0009547c_1, GT_LOAD_P(GenVt_0009547c_ptr, entry->f_0)->f_78)(entry, frame.f_1c, frame.f_20), state != 0)))
  {
    gen_callee_34bc25_0014d8f4(value3, frame.f_1c[0]);
    gen_callee_fbb6e5_0014d904(value3, frame.f_20[0]);
  }
  return state;
}
