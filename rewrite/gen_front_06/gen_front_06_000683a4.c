/* GT PSP EBOOT 0x000683a4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_000683a4(GenObj_front_06_arg0_c2ea66 *value, u32 value2)
{
  GenFrame_000683a4 frame;
  s32 state;
  u32 word;
  GenObj_front_06_000683a4_tmp3 *entry;
  entry = GT_LOAD_P(GenObj_front_06_000683a4_tmp3, value->f_4);
  gen_callee_250a61_0038fcd8(frame.f_1c, value2, frame.f_1f);
  entry = gen_callee_723971_0038fd94(((void *) entry) + 0x1f4, frame.f_1c);
  if ((((void *) (((GenObj_front_06_000683a4_tmp3 *) ((void *) GT_LOAD_P(GenObj_front_06_000683a4_tmp3, frame.f_1c[0]) + (-0xc))))) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(((GenObj_front_06_000683a4_tmp3 *) ((void *) GT_LOAD_P(GenObj_front_06_000683a4_tmp3, frame.f_1c[0]) + (-4))), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(((GenObj_front_06_000683a4_tmp3 *) ((void *) GT_LOAD_P(GenObj_front_06_000683a4_tmp3, frame.f_1c[0]) + (-0xc))), &frame.f_20);
  }
  word = 0;
  if ((((void *) GT_LOAD_P(GenObj_front_06_000683a4_tmp3, value->f_4)) + 0x1f8) != entry)
  {
    word = entry->f_14;
  }
  return word;
}
