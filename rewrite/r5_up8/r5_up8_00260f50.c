/* GT PSP EBOOT 0x00260f50 - leaf helper */
#include "r5_up8.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r5_up8_00260f50(GenObj_up8_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ce908);
  gen_callee_06b80a_00271a88(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return gen_callee_74315b_00257b84(object, 0x14);
}
