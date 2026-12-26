/* GT PSP EBOOT 0x002bf22c - leaf helper */
#include "r5_up118.h"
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

u32 r5_r5_2b_2c_tail_002bf22c(GenObj_r5_2b_2c_tail_arg0_06fa9e *source_object)
{
  if (source_object->f_4 != '\0')
  {
    source_object->f_5 = 1;
    source_object->f_4 = 0;
    callee_0031799c(source_object->f_0);
    source_object->f_0 = 0;
  }
  return 1;
}
