/* GT PSP EBOOT 0x00224d8c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00224d8c(u32 value, s32 value2, GenObj_save_22_arg2_6ce347 *object3)
{
  GenFrame_00224d8c frame;
  s32 state;
  GenObj_save_22_00224d8c_ptr *entry;
  (void) value;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00224d8c_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a754c);
    }
    GT_LOAD_FN(GenVfn_00224d8c_1, GT_LOAD_P(GenVt_00224d8c_ptr, entry->f_0)->f_c)(frame.f_1c, entry);
    gen_callee_66c7bf_002b9cbc(GT_LOAD_P(u8, frame.f_1c[0]));
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
