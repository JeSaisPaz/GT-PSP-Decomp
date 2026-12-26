/* GT PSP EBOOT 0x00294b10 - leaf helper */
#include "r5_up80.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up80_00294b10(GenObj_up80_arg0_b9d104 *source_object)
{
  callee_00272acc(source_object);
  GT_STORE_P(source_object->f_0 , gen_tbl_004b3108);
  source_object->f_14 = 0;
  source_object->f_1c = 0;
  source_object->f_18 = 0;
  source_object->f_20 = 0;
  return;
}
