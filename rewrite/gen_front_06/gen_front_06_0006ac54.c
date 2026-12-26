/* GT PSP EBOOT 0x0006ac54 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0006ac54(GenObj_front_06_arg0_9f4424 *value, void *value2, void *value3)
{
  GenFrame_0006ac54 frame;
  s32 state;
  GenObj_front_06_0006ac54_ptr *entry;
  entry = ((void *) GT_LOAD_P(GenObj_front_06_0006ac54_ptr, value->f_70)) + 0xc;
  if ((value3 == 0) || ((state = gen_callee_02250e_003778c4(value3, gen_str_0049b790), state != 0)))
  {
    GT_LOAD_FN(GenVfn_0006ac54_1, GT_LOAD_P(GenVt_0006ac54_ptr, entry->f_0)->f_c)(frame.f_50, entry);
    gen_callee_1d2736_0034a734(value2, frame.f_50);
    gen_callee_ef32d0_0034c7b8(value2);
    return 1;
  }
  return 0;
}
