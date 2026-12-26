/* GT PSP EBOOT 0x000782bc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000782bc(GenObj_front_06_arg0_ffeade *value, u32 *object2)
{
  if (value->f_364 < 0x18)
  {
    *((u32 *) (((void *) (((void *) value) + (value->f_364 * 0xc))) + 0xc)) = *object2;
    value->f_364 = value->f_364 + 1;
  }
  return;
}
