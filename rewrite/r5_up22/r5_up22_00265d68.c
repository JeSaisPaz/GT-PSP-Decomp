/* GT PSP EBOOT 0x00265d68 - leaf helper */
#include "r5_up22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r5_up22_00265d68(GenObj_up22_arg0_682b06 *object)
{
  if (object->f_0 == 0)
  {
    return;
  }
  gen_callee_98d07a_00265d3c(GT_LOAD_P(void, object->f_0_ptr));
  return;
}
