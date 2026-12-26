/* GT PSP EBOOT 0x0011eb34 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_0011eb34(GenObj_r2_sample_arg0_e94a52 *object, u32 value2, u32 value3)
{
  (void) value2;
  gen_callee_00121fe4(object, value2);
  GT_STORE_P(object->f_0 , gen_tbl_004c1ea0);
  gen_callee_00122398(((void *) object) + 0xc);
  object->f_8 = value3;
  gen_callee_00122488(((void *) object) + 0xc, gen_arrs32_004d9d20, 1, 0, 0, 0, 0.0f, 0.0f, 0.0f);
  return;
}
