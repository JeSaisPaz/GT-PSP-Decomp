/* GT PSP EBOOT 0x002614e4 - leaf helper */
#include "r5_up8.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r5_up8_002614e4(GenObj_up8_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ce9a8);
  gen_callee_3403e7_002579ec(((void *) object) + 0x18);
  gen_callee_06b80a_00271a88(((void *) object) + 0xc);
  gen_callee_00f46b_00265d68(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return gen_callee_74315b_00257b84(object, 0x1c);
}
