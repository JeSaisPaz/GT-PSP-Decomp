/* GT PSP EBOOT 0x00094f30 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00094f30(GenObj_front_08_arg0_a2ff6c *object)
{
  gen_callee_a1c831_000f4884(object);
  GT_STORE_P(object->f_0 , gen_tbl_004be020);
  gen_callee_03ee26_00093b8c(((void *) object) + 0x20);
  GT_STORE_P(object->f_0 , gen_tbl_004be190);
  object->f_50 = 0;
  return;
}
