/* GT PSP EBOOT 0x000623ec - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000623ec(GenObj_front_06_arg0_cd63f9 *object)
{
  s32 offset;
  gen_callee_8940b3_00331254(object->f_0);
  object->f_0 = 0;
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
