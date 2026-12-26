/* GT PSP EBOOT 0x0021c5fc - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021c5fc(u32 *object, s32 value2, GenObj_save_21_arg2_b95454 *object3)
{
  GenFrame_0021c5fc frame;
  s32 state;
  s32 word;
  u32 result;
  GenObj_save_21_0021c5fc_ptr *entry;
  if (0 < value2)
  {
    state = gen_callee_135f5f_002bf2a4();
    result = 0;
    if (state != 0)
    {
      entry = GT_LOAD_P(GenObj_save_21_0021c5fc_ptr, object3->f_0);
      if (entry == 0)
      {
        gen_callee_14d76a_00257b7c(gen_str_004a66b4, 0);
        word = 0;
      }
      else
      {
        (void) word;
      }
      GT_LOAD_FN(GenVfn_0021c5fc_1, GT_LOAD_P(GenVt_0021c5fc_ptr, entry->f_0)->f_c)(frame.f_18, entry);
      result = gen_callee_37dc96_002c0050(state, GT_LOAD_P(u8, frame.f_18[0]));
      if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), frame.f_20);
      }
    }
    gen_callee_7fbf53_00293a6c(&frame.f_1c, result);
    if (object != (&frame.f_1c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_1c);
    }
    gen_callee_3403e7_002579ec(&frame.f_1c);
  }
  return;
}
