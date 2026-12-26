/* GT PSP EBOOT 0x00262bc0 - leaf helper */
#include "r5_up13.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r5_up13_00262bc0(GenObj_up13_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cede0);
  gen_callee_00f46b_00265d68(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return gen_callee_74315b_00257b84(object, 0xc);
}
