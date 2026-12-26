/* GT PSP EBOOT 0x0009bdc4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_0009bdc4(GenObj_front_08_arg0_d03d33 *value, s32 value2)
{
  return ((value2 * 0x30) + value->f_c) + 0x8f8;
}
