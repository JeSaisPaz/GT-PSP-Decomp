/* GT PSP EBOOT 0x0008d140 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008d140(GenObj_front_08_arg0_119ba7 *object)
{
  u32 result;
  u32 result2;
  if (((u8) object->f_ac) == '\0')
  {
    return;
  }
  result = object->f_a4;
  result2 = object->f_a8;
  object->f_a4 = 0;
  object->f_0 = result;
  object->f_4 = result2;
  object->f_a8 = 0;
  gen_callee_f0731d_0008b53c(((void *) object) + 8, result, result2);
  return;
}
