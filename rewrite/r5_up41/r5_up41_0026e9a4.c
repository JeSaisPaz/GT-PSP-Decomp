/* GT PSP EBOOT 0x0026e9a4 - leaf helper */
#include "r5_up41.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 *r5_up41_0026e9a4(GenObj_up41_arg0_f9309e *object, s32 value2, u32 *object3)
{
  u32 *handle;
  value2 = object->f_c + value2;
  if (object->f_10 < value2)
  {
    object->f_10 = value2;
  }
  handle = ((void *) GT_LOAD_P(void, object->f_0)) + (value2 * 4);
  if (handle != object3)
  {
    gen_callee_421647_00257ad8(handle, *object3);
  }
  return handle;
}
