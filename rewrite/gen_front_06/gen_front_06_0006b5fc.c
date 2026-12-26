/* GT PSP EBOOT 0x0006b5fc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006b5fc(GenObj_front_06_arg0_6e1a7d *object, void *object2, u32 value3)
{
  GenObj_front_06_0006b5fc_tmp *entry;
  gen_callee_eb5189_00066d04(object, object2, value3);
  GT_STORE_P(object->f_0 , gen_tbl_004bb7d8);
  entry = gen_callee_0c0786_0035e344(0x1d0);
  gen_callee_d7c68d_0006f47c(entry);
  gen_callee_06b11b_0006bc04(((void *) entry) + 0x64);
  entry->f_84 = 0x3f800000;
  GT_STORE_P(entry->f_90 , gen_tbl_004d31e8);
  GT_STORE_P(entry->f_134 , gen_arru8_005712a4);
  GT_STORE_P(entry->f_130 , gen_arru8_005712a4);
  entry->f_78 = 0;
  entry->f_7c = 0;
  entry->f_80 = 0;
  entry->f_138 = 0;
  entry->f_13c = 0;
  entry->f_140 = 0;
  GT_STORE_P(object->f_70_ptr1 , entry);
  if ((gen_u8_005712f0 == '\0') && ((entry = gen_callee_156196_0036041c(gen_arrs8_005712f0), entry != 0)))
  {
    GT_STORE_P(gen_ptr_005712f8 , gen_tbl_004bb810);
    gen_callee_a3228d_00360494(gen_arru8_005712f0);
  }
  GT_STORE_P(object->f_74 , gen_arru8_005712f8);
  gen_callee_d14432_00066aa4(object, GT_LOAD_P(GenObj_front_06_0006b5fc_tmp, object->f_70));
  return;
}
