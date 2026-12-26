/* GT PSP EBOOT 0x002b5d48 - leaf helper */
#include "r5_up92.h"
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

void r5_up92_002b5d48(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_0d90c5_00438050(gen_arru32_004fba10);
      gen_callee_42bec6_00318548(gen_arru32_004fb9f0);
      gen_callee_ce4ff1_00438080(gen_arru32_004fb9bc);
      gen_callee_ce4ff1_00438080(gen_arru32_004fb988);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    GT_STORE_P(gen_ptr_004fb988 , gen_tbl_004d1fa8);
    gen_callee_604c36_0031b878(gen_arru32_004fb988);
    GT_STORE_P(gen_ptr_004fb9bc , gen_tbl_004d1fa8);
    gen_callee_604c36_0031b878(gen_arru32_004fb9bc);
    gen_callee_20e716_003187a8(gen_arru32_004fb9f0);
    GT_STORE_P(gen_ptr_004fba10 , gen_tbl_004d1f98);
    gen_callee_82efda_0031bd74(gen_arru32_004fba10);
    return;
  }
  return;
}
