/* GT PSP EBOOT 0x00091544 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00091544(GenObj_front_08_arg0_5c4f79 *value, void *object2)
{
  if (value->f_14 == 1)
  {
    return gen_callee_6880e0_000910e0(value, object2);
  }
  else
  {
    return gen_callee_d7d44b_000911fc(value, object2);
  }
}
