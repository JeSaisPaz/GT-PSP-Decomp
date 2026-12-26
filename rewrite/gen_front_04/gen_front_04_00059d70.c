/* GT PSP EBOOT 0x00059d70 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00059d70(GenObj_front_04_arg0_b12794 *value)
{
  s32 offset;
  value = ((void *) value) + 0x3e90;
  gen_callee_65709b_00332018(value, 0, 0xc0);
  offset = 0;
  do
  {
    offset = offset + 1;
    value->f_8 = 0xff;
    value->f_9 = 0xff;
    value->f_a = 1;
    value = ((void *) value) + 0x18;
  }
  while (offset != 8);
  return (u32) offset;
}
