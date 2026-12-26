/* GT PSP EBOOT 0x002340b8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_002340b8(GenObj_save_23_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cd6e0);
  gen_callee_c8ccdb_00233dd0(1);
  return gen_callee_cf9bd4_002740b0(object);
}
