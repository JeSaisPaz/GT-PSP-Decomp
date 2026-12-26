/* GT PSP EBOOT 0x001babdc - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001babdc(GenObj_c2r3_sample_arg0_bcb5a2 *object)
{
  gen_callee_001de0d0(object);
  GT_STORE_P(object->f_0 , gen_tbl_004c6568);
  GT_STORE_P(object->f_38 , gen_tbl_004c67a8);
  gen_callee_00215cc0(((void *) object) + 0x22c);
  gen_callee_001bd5fc(((void *) object) + 0x264, gen_arrs32_004f2ed8);
  object->f_2a8 = 0xffffffff;
  object->f_2ac = 0;
  gen_callee_00324dcc(((void *) object) + 0x2b0);
  object->f_268 = 0;
  object->f_2d8 = 0;
  object->f_2dc = 0;
  return;
}
