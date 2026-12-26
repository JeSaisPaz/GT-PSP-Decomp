/* GT PSP EBOOT 0x00272764 - leaf helper */
#include "r5_up45.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up45_00272764(GenObj_up45_arg0_adf6af *source_object, void *object2)
{
  source_object->f_4 = 1;
  source_object->f_0 = 0;
  callee_00264fd4(((void *) source_object) + 8, object2);
  return;
}
