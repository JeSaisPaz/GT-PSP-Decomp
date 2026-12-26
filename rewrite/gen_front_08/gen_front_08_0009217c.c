/* GT PSP EBOOT 0x0009217c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009217c(GenObj_front_08_arg0_8b2bd3 *value, s32 value2)
{
  s32 state;
  if ((((value->f_6c == 0) || (value2 == 0)) || (((u8) value->f_a8) != '\0')) || (((state = gen_callee_2a334c_0009317c(((void *) value) + 0x20), (state != 0) || (((u8) value->f_b) != '\0'))) || (((u8) value->f_8) != '\0')))
  {
    return;
  }
  gen_callee_32f361_00127b1c(value->f_6c_u32, value2);
  return;
}
