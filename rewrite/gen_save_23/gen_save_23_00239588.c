/* GT PSP EBOOT 0x00239588 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00239588(u32 value, s32 value2, GenObj_save_23_arg2_b52fd1 *object3)
{
  GenFrame_00239588 frame;
  s32 state;
  GenObj_save_23_00239588_ptr *entry;
  (void) value;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_23_00239588_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a97cc);
    }
    GT_LOAD_FN(GenVfn_00239588_1, GT_LOAD_P(GenVt_00239588_ptr, entry->f_0)->f_c)(frame.f_1c, entry);
    gen_callee_5fa148_00345814(gen_arru32_00565524, GT_LOAD_P(u8, frame.f_1c[0]));
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
