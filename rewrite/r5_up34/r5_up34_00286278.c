/* GT PSP EBOOT 0x00286278 - leaf helper */
#include "r5_up34.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up34_00286278(GenObj_up34_arg0_a31912 *object, void *value2, void *value3)
{
  gen_callee_d1a24a_00258fb8(object, gen_arru8_004f2fdc);
  GT_STORE_P(object->f_0 , gen_tbl_004cf438);
  gen_callee_42f86d_00272abc(((void *) object) + 0x18, value2);
  gen_callee_42f86d_00272abc(((void *) object) + 0x1c, value3);
  return;
}
