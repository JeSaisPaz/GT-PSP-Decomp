/* GT PSP EBOOT 0x002611d8 - leaf helper */
#include "r5_up8.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r5_up8_002611d8(GenObj_up8_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ce958);
  gen_callee_00f46b_00265d68(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return;
}
