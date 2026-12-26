/* GT PSP EBOOT 0x001b3178 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_c2r3_sample_001b3178(GenObj_c2r3_sample_arg0_4e07d3 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004c6c10);
  GT_STORE_P(object->f_38 , gen_tbl_004c6e6c);
  gen_callee_002579ec(((void *) object) + 0x134);
  gen_callee_002579ec(((void *) object) + 0x130);
  gen_callee_002579ec(((void *) object) + 0x12c);
  return gen_callee_0019e9e4(object);
}
