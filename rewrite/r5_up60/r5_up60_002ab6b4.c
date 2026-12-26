/* GT PSP EBOOT 0x002ab6b4 - leaf helper */
#include "r5_up60.h"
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

u32 r5_up60_002ab6b4(void *value, GenObj_up60_arg1_682b06 *object2)
{
  u32 result;
  void *handle;
  handle = (void *) GT_LOAD_P(void, object2->f_0_ptr);
  if (handle != 0)
  {
    result = gen_callee_9abb16_002ab4bc();
    handle = gen_callee_2796d8_00272f20(handle, result);
    if (handle != 0)
    {
      gen_callee_10fe37_00257ad8(value, object2->f_0);
      return 1;
    }
  }
  return 0;
}
