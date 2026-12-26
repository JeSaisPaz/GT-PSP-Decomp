/* GT PSP EBOOT 0x003207e4 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r6_sample_003207e4(GenObj_r6_sample_arg0_9eba0d *object, u32 value2, u32 value3, u32 value4)
{
  gen_callee_00320954(object, value2, value3, value4);
  GT_STORE_P(object->f_0 , gen_tbl_004d5610);
  return gen_callee_00324dcc(((void *) object) + 0x1c);
}
