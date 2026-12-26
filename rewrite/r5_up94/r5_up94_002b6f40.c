/* GT PSP EBOOT 0x002b6f40 - leaf helper */
#include "r5_up94.h"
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

u32 r5_up94_002b6f40(u32 source, GenObj_up94_arg3_9266ff *source_object, u32 key, u32 flag, float input, float target)
{
  void *data_ptr;
  if (source_object->f_4 == 0)
  {
    data_ptr = callee_002cfba4(key);
    return callee_002b6de0(source, data_ptr, flag & 0xff, input, target);
  }
  return 0;
}
