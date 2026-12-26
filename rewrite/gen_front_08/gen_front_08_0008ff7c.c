/* GT PSP EBOOT 0x0008ff7c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008ff7c(GenObj_front_08_arg0_f9b12c *object)
{
  GenObj_front_08_0008ff7c_ptr *entry;
  s32 state;
  entry = gen_callee_0c0786_0035e344(0xc);
  entry->f_0 = 0;
  entry->f_4 = 0;
  entry->f_8 = 0;
  GT_STORE_P(object->f_0_ptr1 , entry);
  if ((gen_u8_00571eb8 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571eb8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571ec0 , gen_tbl_004bdda8);
    gen_callee_a3228d_00360494(gen_arru8_00571eb8);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00571ec0);
  gen_callee_f705e3_0008fbac(object, 0x40);
  return;
}
