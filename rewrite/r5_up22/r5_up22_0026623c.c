/* GT PSP EBOOT 0x0026623c - leaf helper */
#include "r5_up22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

GenObj_up22_arg1_682b06 *r5_up22_0026623c(GenObj_up22_arg1_682b06 *object, GenObj_up22_arg1_682b06 *object2)
{
  if (object != object2)
  {
    if (object2->f_0 != 0)
    {
      gen_callee_ee3ed0_00265638(GT_LOAD_P(void, object2->f_0_ptr));
    }
    if (object->f_0 != 0)
    {
      gen_callee_98d07a_00265d3c(GT_LOAD_P(void, object->f_0_ptr));
    }
    object->f_0 = object2->f_0;
  }
  return object;
}
