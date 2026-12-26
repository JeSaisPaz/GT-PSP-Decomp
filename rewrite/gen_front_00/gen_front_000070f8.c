/* GT PSP EBOOT 0x000070f8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_000070f8(u32 value, u32 value2, s32 value3, GenObj_front_arg3_e92c20 *object4)
{
  GenFrame_000070f8 frame;
  s32 state;
  GenObj_front_000070f8_ptr *entry;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_front_000070f8_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_0049432c);
    }
    GT_LOAD_FN(GenVfn_000070f8_1, GT_LOAD_P(GenVt_000070f8_ptr, entry->f_0)->f_c)(frame.f_1c, entry);
    gen_callee_000131e4(GT_LOAD_P(u8, frame.f_1c[0]));
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
