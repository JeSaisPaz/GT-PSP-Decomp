/* GT PSP EBOOT 0x00072e04 - leaf helper */
#include "gen_sg2_c3.h"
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

void gen_sg2_c3_00072e04(void *value, u32 value2)
{
  GenFrame_00072e04 frame;
  GenObj_sg2_c3_00072e04_tmp *entry;
  gen_callee_8f6f21_002b45f0(frame.f_28, value2);
  gen_callee_717f63_000715e4(value, &frame.f_2c, frame.f_28, 1);
  if ((0 < frame.f_20) && ((entry = gen_callee_077c3c_000716f0(value, gen_tbl_0049c070, gen_str_0049c074), entry != 0)))
  {
    entry = gen_callee_3a66a1_000717b0(value, gen_str_0049c074);
    if (entry != 0)
    {
      entry->f_44 = frame.f_2c;
    }
  }
  if ((((void *) (((GenObj_sg2_c3_00072e04_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c3_00072e04_tmp, frame.f_28[0]) + (-0xc))))) != gen_arru8_00571298) && ((gt_xadd_0035c804(((GenObj_sg2_c3_00072e04_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c3_00072e04_tmp, frame.f_28[0]) + (-4))), 0xffffffff) < 1)))
  {
    gen_callee_42d816_0038f554(((GenObj_sg2_c3_00072e04_tmp *) ((void *) GT_LOAD_P(GenObj_sg2_c3_00072e04_tmp, frame.f_28[0]) + (-0xc))), frame.f_30);
  }
  return;
}
