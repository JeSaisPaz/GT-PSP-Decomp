/* GT PSP EBOOT 0x002636a8 - leaf helper */
#include "r5_up15.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r5_up15_002636a8(GenObj_up15_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ceef8);
  gen_callee_3403e7_002579ec(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return gen_callee_74315b_00257b84(object, 0xc);
}
