/* GT PSP EBOOT 0x000a044c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_08_arg0_b293d0 *gen_front_08_000a044c(GenObj_front_08_arg0_b293d0 *object, GenObj_front_08_arg1_6216ce *value2)
{
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  if (value2->f_18 != 0)
  {
    gen_callee_4ac66f_00151358(value2->f_18, object);
  }
  return object;
}
