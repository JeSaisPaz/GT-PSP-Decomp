/* GT PSP EBOOT 0x000099f8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_000099f8(GenObj_front_arg0_43b08d *object)
{
  GT_STORE_P(object->f_38 , gen_tbl_004b5788);
  GT_STORE_P(object->f_0 , gen_tbl_004b5550);
  return gen_callee_00167c0c(object);
}
