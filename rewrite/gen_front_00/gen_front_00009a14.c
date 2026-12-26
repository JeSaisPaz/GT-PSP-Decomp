/* GT PSP EBOOT 0x00009a14 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_00009a14(GenObj_front_arg0_43b08d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b5550);
  GT_STORE_P(object->f_38 , gen_tbl_004b5788);
  gen_callee_00167c0c(object);
  return gen_callee_00257c54(object, 0xf0, 4);
}
