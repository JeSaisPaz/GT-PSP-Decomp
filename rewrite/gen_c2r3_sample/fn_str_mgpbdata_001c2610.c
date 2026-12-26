/* GT PSP EBOOT 0x001c2610 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 fn_str_mgpbdata_001c2610(GenObj_c2r3_sample_arg0_f25413 *value, u32 *object2, u8 *object3, u32 *object4)
{
  GenObj_c2r3_sample_001c2610_tmp *entry;
  s32 state;
  gen_callee_003304e0(gen_arru8_004f0e98);
  *object4 = 0;
  *object3 = 0;
  for (entry = GT_LOAD_P(GenObj_c2r3_sample_001c2610_tmp, value->f_54); ((void *) entry) != (((void *) value) + 0x4c); entry = gen_callee_0035b100(entry))
  {
    state = entry->f_14;
    if (state == 0)
    {
      gen_callee_00257b7c(gen_str_004a238c);
    }
    state = gen_callee_001ecb04(state, *object2, object3, object4);
    if (state != 0)
      goto label_1;
  }

  state = 0;
  label_1:
  gen_callee2_0033057c(gen_arru8_004f0e98);

  return state;
}
