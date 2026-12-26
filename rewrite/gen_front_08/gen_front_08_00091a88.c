/* GT PSP EBOOT 0x00091a88 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00091a88(GenObj_front_08_arg0_5c4f79 *value, void *object2)
{
  if (value->f_14 == 1)
  {
    return gen_callee_9ebe89_00090f64(value, object2);
  }
  else
  {
    return gen_callee_9420c6_000915d4(value, object2);
  }
}
