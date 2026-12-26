/* GT PSP EBOOT 0x000f608c - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_000f608c(GenObj_r2_sample_arg0_301410 *object, u32 value2)
{
  GenObj_r2_sample_000f608c_ptr *entry;
  s32 state;
  entry = gen_callee_0035e344(0x20);
  GT_STORE_P(entry->f_0 , gen_tbl_004c00c0);
  entry->f_c = 0;
  entry->f_8 = 0;
  entry->f_4 = 0;
  entry->f_10 = 0;
  entry->f_18 = 0;
  entry->f_14 = 0;
  entry->f_1c = value2;
  GT_STORE_P(object->f_0 , entry);
  if ((gen_u8_00572150 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00572150), state != 0)))
  {
    GT_STORE_P(gen_ptr_00572158 , gen_tbl_004c00e0);
    gen_callee_00360494(gen_arru8_00572150);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00572158);
  return;
}
