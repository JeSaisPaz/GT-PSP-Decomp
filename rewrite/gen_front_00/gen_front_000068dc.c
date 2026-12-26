/* GT PSP EBOOT 0x000068dc - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_000068dc(GenObj_front_arg0_43b08d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b5ef0);
  GT_STORE_P(object->f_38 , gen_tbl_004b6128);
  gen_callee_00167c0c(object);
  return gen_callee_00257c54(object, 0xf0, 4);
}
