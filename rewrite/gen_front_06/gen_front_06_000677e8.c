/* GT PSP EBOOT 0x000677e8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000677e8(GenObj_front_06_arg0_ce5513 *value)
{
  GenFrame_000677e8 frame;
  u32 result;
  GenObj_front_06_000677e8_tmp2 *entry;
  entry = GT_LOAD_P(GenObj_front_06_000677e8_tmp2, value->f_4);
  if (entry->f_28 == 0)
  {
    result = gen_callee_be4eff_0035e344(0x78);
    gen_callee_30d82c_0006b5fc(result, gen_str_0049b6b4, value);
    entry->f_28_u32 = result;
    entry = gen_callee_4330f2_000669a0(GT_LOAD_P(GenObj_front_06_000677e8_tmp2, value->f_4)->f_28_u32, 2);
    if (entry != 0)
    {
      frame.f_30 = gen_data_00485130;
      frame.f_2c = gen_data_00485134;
      frame.f_28 = gen_data_00485138;
      frame.f_24 = gen_data_00485124;
      frame.f_20 = gen_data_00485128;
      frame.f_1c = gen_data_0048512c;
      gen_callee_c4d2be_002f0408(((void *) entry) + 0xc, gen_arru8_00485118, &frame.f_30, &frame.f_24);
      gen_callee_6e0715_002f0458(60.0f, ((void *) entry) + 0xc);
    }
    gen_callee_d5220a_fix135ae8_00066dec(GT_LOAD_P(GenObj_front_06_000677e8_tmp2, value->f_4)->f_28_u32, 1);
    entry = GT_LOAD_P(GenObj_front_06_000677e8_tmp2, value->f_4);
  }
  if (entry->f_2c == 0)
  {
    result = gen_callee_be4eff_0035e344(0x78);
    gen_callee_44c5c0_0006a7a8(result, gen_str_0049b6b4, value);
    entry->f_2c_u32 = result;
    gen_callee_d5220a_fix135ae8_00066dec(GT_LOAD_P(GenObj_front_06_000677e8_tmp2, value->f_4)->f_2c_u32, 1);
  }
  return;
}
