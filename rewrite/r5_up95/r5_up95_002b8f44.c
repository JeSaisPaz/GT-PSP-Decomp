/* GT PSP EBOOT 0x002b8f44 - leaf helper */
#include "r5_up95.h"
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

void *r5_up95_002b8f44(GenObj_up95_arg0_a31912 *source_object)
{
  GT_STORE_P(source_object->f_0 , gen_tbl_004d22b8);
  gen_data_004fbaac = 0;
  return callee_002b9254(source_object);
}
