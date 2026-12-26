/* GT PSP EBOOT 0x00239118 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00239118(GenObj_save_23_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cda10);
  gen_callee_da16fc_00324be0(((void *) object) + 0x14);
  return gen_callee_cf9bd4_002740b0(object);
}
