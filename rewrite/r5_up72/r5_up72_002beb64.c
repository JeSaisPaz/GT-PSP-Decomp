/* GT PSP EBOOT 0x002beb64 - leaf helper */
#include "r5_up72.h"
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

void r5_up72_002beb64(GenObj_up72_arg0_cd63f9 *source_object, u32 source, u32 input)
{
  source_object->f_0 = source;
  source_object->f_4 = input;
  GT_STORE_P(gen_ptr_004fbca8 , source_object);
  return;
}
