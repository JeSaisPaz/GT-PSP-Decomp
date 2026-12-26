/* GT PSP EBOOT 0x002939a0 - leaf helper */
#include "r5_up79.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up79_002939a0(void *source, GenObj_up79_arg1_682b06 *source_object)
{
  u32 outcome;
  void *data_ptr;
  data_ptr = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
  if (data_ptr != 0)
  {
    outcome = callee_00293344();
    data_ptr = callee_00272f20(data_ptr, outcome);
    if (data_ptr != 0)
    {
      callee_10fe37_00257ad8(source, source_object->f_0);
      return 1;
    }
  }
  return 0;
}
