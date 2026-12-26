/* GT PSP EBOOT 0x0026e8a0 - leaf helper */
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

void r5_up41_0026e8a0(GenObj_up41_arg0_6146fa *object, u32 *object2)
{
  u32 *handle;
  s32 offset;
  offset = object->f_1c;
  handle = ((void *) GT_LOAD_P(void, object->f_0)) + (offset * 4);
  if (handle != object2)
  {
    gen_callee_421647_00257ad8(handle, *object2);
    offset = object->f_1c;
  }
  if (object->f_18 < offset)
  {
    object->f_18 = offset;
  }
  object->f_1c = offset + 1;
  return;
}
