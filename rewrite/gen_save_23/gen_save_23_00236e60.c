/* GT PSP EBOOT 0x00236e60 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00236e60(GenObj_save_23_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b79a0);
  gen_callee_49391b_002366fc(object);
  gen_callee_3403e7_002579ec(((void *) object) + 0x34);
  gen_callee_3403e7_002579ec(((void *) object) + 0x30);
  return gen_callee_cf9bd4_002740b0(object);
}
