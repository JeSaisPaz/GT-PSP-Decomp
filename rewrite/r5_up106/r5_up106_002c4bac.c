/* GT PSP EBOOT 0x002c4bac - leaf helper */
#include "r5_up106.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up106_002c4bac(GenObj_up106_arg0_5eed09 *source_object)
{
  callee_002d1b80(((void *) source_object) + 8);
  GT_STORE_P(source_object->f_4_ptr1 , source_object);
  source_object->f_0 = 0;
  return;
}
