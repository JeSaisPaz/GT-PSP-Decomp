/* GT PSP EBOOT 0x00094e64 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00094e64(GenObj_front_08_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004be020);
  gen_callee_dce70a_000938b4(((void *) object) + 0x20);
  GT_STORE_P(object->f_0 , gen_tbl_004bfe60);
  gen_callee_b738e8_00360654(object);
  return;
}
