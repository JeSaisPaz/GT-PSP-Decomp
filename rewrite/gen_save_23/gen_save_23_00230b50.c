/* GT PSP EBOOT 0x00230b50 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00230b50(GenObj_save_23_arg0_5cae45 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004cdb20);
  if (GT_LOAD_P(u32, object->f_14) != 0)
  {
    gen_callee_ae27dd_0032a28c(GT_LOAD_P(u32, object->f_14));
  }
  gen_callee_3403e7_002579ec(((void *) object) + 0x18);
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x24, 4);
}
