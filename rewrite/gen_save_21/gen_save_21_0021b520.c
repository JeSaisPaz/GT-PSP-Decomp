/* GT PSP EBOOT 0x0021b520 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021b520(u32 value, s32 value2, GenObj_save_21_arg2_4ec4bd *object3)
{
  GenFrame_0021b520 frame;
  s32 state;
  GenObj_save_21_0021b520_ptr *entry;
  (void) value;
  if (value2 == 0)
  {
    gen_callee_ed5354_002492f0(gen_data_004f28e8, value2);
  }
  else
    if (value2 == 1)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021b520_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6480);
    }
    GT_LOAD_FN(GenVfn_0021b520_1, GT_LOAD_P(GenVt_0021b520_ptr, entry->f_0)->f_c)(frame.f_1c, entry);
    gen_callee_d45702_002492f0(gen_data_004f28e8, GT_LOAD_P(u8, frame.f_1c[0]));
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
