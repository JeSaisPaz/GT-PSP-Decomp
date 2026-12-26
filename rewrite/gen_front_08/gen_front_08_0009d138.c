/* GT PSP EBOOT 0x0009d138 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009d138(GenObj_front_08_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004be7d0);
  return gen_callee_1cdbf8_00304340(object);
}
