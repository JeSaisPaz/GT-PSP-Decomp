/* GT PSP EBOOT 0x00223538 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00223538(u8 *object, s32 value2, GenObj_save_22_arg2_be2603 *object3)
{
  GenFrame_00223538 frame;
  s32 state;
  GenObj_save_22_00223538_ptr *entry;
  float fvalue;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00223538_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a73ac);
      state = 0;
    }
    else
    {
      (void) state;
    }
    state = GT_LOAD_FN(GenVfn_00223538_1, GT_LOAD_P(GenVt_00223538_ptr, entry->f_0)->f_3c)(entry);
    state = gen_callee_9a45f6_00222f3c(gen_arru8_004f24fc, state != 0);
    fvalue = (float) state;
    if (1e+06f <= fvalue)
    {
      fvalue = 100.0f;
    }
    else
      if (0.0f < fvalue)
    {
      fvalue = GenDivF(fvalue, 10000.0f);
    }
    gen_callee_b1b8e1_00283eec(frame.f_20, fvalue);
    if (((void *) object) != frame.f_20)
    {
      gen_callee_421647_00257ad8(object, frame.f_20[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
