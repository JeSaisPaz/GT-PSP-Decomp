/* GT PSP EBOOT 0x00006330 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00006330(GenObj_front_arg0_c6ec89 *object)
{
  GenObj_front_00006330_ptr *entry;
  s32 state;
  gen_callee_001feb98(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b5c78);
  GT_STORE_P(object->f_38 , gen_tbl_004b5ed0);
  entry = gen_callee_0035e344(0x1c);
  entry->f_14 = 0x42c80000;
  entry->f_18 = 0x3f800000;
  entry->f_0 = 0;
  entry->f_4 = 0;
  entry->f_8 = 0;
  entry->f_c = 0;
  entry->f_10 = 0x42c80000;
  GT_STORE_P(object->f_118_ptr1 , entry);
  if ((gen_u8_00570fe0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00570fe0), state != 0)))
  {
    GT_STORE_P(gen_ptr_00570fe8 , gen_tbl_004b7cd0);
    gen_callee_00360494(gen_arru8_00570fe0);
  }
  GT_STORE_P(object->f_11c , gen_arru8_00570fe8);
  return;
}
