/* GT PSP EBOOT 0x000623a0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000623a0(GenObj_front_06_arg0_cd63f9 *object)
{
  s32 offset;
  u32 result;
  offset = gen_callee_d33984_00062174();
  result = gen_callee_483130_003275e0(offset << 6);
  object->f_0 = result;
  offset = 0;
  do
  {
    offset = offset + 1;
    object->f_4 = 0xffffffff;
    object = (void *) (&object->f_4);
  }
  while (offset != 0x40);
  return;
}
