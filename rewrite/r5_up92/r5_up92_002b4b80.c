/* GT PSP EBOOT 0x002b4b80 - leaf helper */
#include "r5_up92.h"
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

void r5_up92_002b4b80(GenObj_up92_arg0_3478b3 *object)
{
  object->f_c = GenBitsF32((u32) 0x3f800000);
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = GenBitsF32((u32) 0x3f800000);
  return;
}
