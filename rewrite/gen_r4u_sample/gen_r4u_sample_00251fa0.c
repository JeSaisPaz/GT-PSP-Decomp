/* GT PSP EBOOT 0x00251fa0 - leaf helper */
#include "gen_r4u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r4u_sample_00251fa0(GenObj_r4u_sample_arg0_9eba0d *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ce0c0);
  return gen_callee_0026e654(object);
}
