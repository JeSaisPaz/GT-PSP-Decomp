/* GT PSP EBOOT 0x00091efc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00091efc(GenObj_front_08_arg0_dc4f44 *value)
{
  s32 state;
  u32 word;
  state = gen_callee_2a334c_0009317c(((void *) value) + 0x20);
  word = 1;
  if ((state != 0) || (value->f_f8 != '\x01'))
  {
    word = 0;
  }
  return word;
}
