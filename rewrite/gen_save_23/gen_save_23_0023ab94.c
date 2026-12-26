/* GT PSP EBOOT 0x0023ab94 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023ab94(GenObj_save_23_arg0_a31912 *object)
{
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cd190);
  gen_callee_3f4c4e_0031d5b8(((void *) object) + 0x18, 0, 0, 0, 0);
  return;
}
