/* GT PSP EBOOT 0x00021020 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front02_00021020(GenObj_front02_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004b9458);
  return gen_callee_002740b0(object);
}
