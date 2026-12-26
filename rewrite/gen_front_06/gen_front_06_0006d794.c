/* GT PSP EBOOT 0x0006d794 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006d794(GenObj_front_06_arg0_008eec *object)
{
  GenObj_front_06_0006d794_ptr *entry;
  s32 state;
  gen_callee_86b8b5_0007a1e0(object);
  GT_STORE_P(object->f_0 , gen_tbl_004bb9a0);
  entry = gen_callee_0c0786_0035e344(0x70);
  entry->f_0 = 0;
  entry->f_4 = 0x3f800000;
  entry->f_c = 0;
  entry->f_10 = 0;
  entry->f_24 = entry->f_24 & 0xfffffff8;
  entry->f_1c = entry->f_c;
  entry->f_20 = entry->f_10;
  entry->f_14 = entry->f_c;
  entry->f_18 = entry->f_10;
  entry->f_8 = 0x40000000;
  entry->f_28 = 0;
  entry->f_30 = 0;
  entry->f_34 = 0;
  entry->f_48 = entry->f_48 & 0xfffffff8;
  entry->f_40 = entry->f_30;
  entry->f_38 = entry->f_30;
  entry->f_2c = 0x3f800000;
  entry->f_44 = entry->f_34;
  entry->f_3c = entry->f_34;
  entry->f_4c = 0;
  entry->f_54 = 0;
  entry->f_58 = 0;
  entry->f_50 = 0x3f800000;
  entry->f_64 = entry->f_54;
  entry->f_68 = entry->f_58;
  entry->f_6c = entry->f_6c & 0xfffffff8;
  entry->f_5c = entry->f_54;
  entry->f_60 = entry->f_58;
  entry->f_24 = entry->f_24 | 4;
  GT_STORE_P(object->f_c_ptr1 , entry);
  if ((gen_u8_00571370 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571370), state != 0)))
  {
    GT_STORE_P(gen_ptr_0057137c , gen_tbl_004bb9c8);
    gen_callee_a3228d_00360494(gen_arru8_00571370);
  }
  GT_STORE_P(object->f_10 , gen_arru8_0057137c);
  return;
}
