/* GT PSP EBOOT 0x00062ab0 - leaf helper */
#include "gen_sg2_b3.h"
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

u32 gen_sg2_b3_00062ab0(u32 value, u32 value2, u32 value3)
{
  GenObj_sg2_b3_00062ab0_ptr *entry;
  u32 word;
  (void) value;
  entry = gen_callee_fadcc8_00062a9c(value);
  if ((entry == 0) || ((entry = (void *) GT_LOAD_FN(GenVfn_00062ab0_1, GT_LOAD_P(GenVt_00062ab0_ptr, entry->f_0)->f_1c)(entry, value3), entry == 0)))
  {
    word = 0;
  }
  else
  {
    GT_LOAD_FN(GenVfn_00062ab0_2, GT_LOAD_P(GenVt_00062ab0_ptr, entry->f_0)->f_10)(entry, value2);
    word = 1;
  }
  return word;
}
