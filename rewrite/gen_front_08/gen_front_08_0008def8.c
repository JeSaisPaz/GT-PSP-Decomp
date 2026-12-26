/* GT PSP EBOOT 0x0008def8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008def8(GenObj_front_08_arg0_4594b0 *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  gen_callee_533580_0008de78(GT_LOAD_P(s32, object->f_0), value2);
  return;
}
