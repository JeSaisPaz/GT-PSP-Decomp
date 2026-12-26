/* GT PSP EBOOT 0x00261894 - leaf helper */
#include "r5_up9.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r5_up9_00261894(GenObj_up9_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cea48);
  gen_callee_00f46b_00265d68(((void *) object) + 0x18);
  gen_callee_00f46b_00265d68(((void *) object) + 0x14);
  gen_callee_06b80a_00271a88(((void *) object) + 8);
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return;
}
