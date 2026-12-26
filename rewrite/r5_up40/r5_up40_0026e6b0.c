/* GT PSP EBOOT 0x0026e6b0 - leaf helper */
#include "r5_up40.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up40_0026e6b0(GenObj_up40_arg0_164036 *source_object, s32 source, s32 input, s32 target, s32 payload)
{
  target = (source + input) + target;
  payload = target + payload;
  source_object->f_8 = source;
  source_object->f_c = source + input;
  source_object->f_1c = target;
  GT_STORE_P(source_object->f_0 , 0);
  source_object->f_4 = payload;
  source_object->f_10 = 0;
  source_object->f_14 = target;
  source_object->f_18 = 0;
  if (payload < 1)
  {
    return;
  }
  GT_STORE_P(source_object->f_0_ptr3 , ((void *) source_object) + 0x20);
  callee_00332018(((void *) source_object) + 0x20, 0, payload * 4);
  return;
}
