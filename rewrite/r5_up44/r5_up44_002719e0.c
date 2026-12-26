/* GT PSP EBOOT 0x002719e0 - leaf helper */
#include "r5_up44.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up44_002719e0(void *source, GenObj_up44_arg1_9eba0d *source_object, s32 input)
{
  callee_0026572c(source, ((void *) GT_LOAD_P(void, source_object->f_0)) + (input * 4));
  return source;
}
