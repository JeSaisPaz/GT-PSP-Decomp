/* GT PSP EBOOT 0x00091c9c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00091c9c(GenObj_front_08_arg0_e4e1da *object)
{
  GenObj_front_08_00091c9c_tmp *entry;
  entry = gen_callee_0c0786_0035e344(0x44);
  gen_callee_eab37c_00127440(entry);
  gen_callee_7f729f_00127440(((void *) entry) + 0x20);
  entry->f_40 = 0;
  GT_STORE_P(object->f_1c_ptr1 , entry);
  if ((gen_u8_00571ed8 == '\0') && ((entry = gen_callee_156196_0036041c(gen_arrs8_00571ed8), entry != 0)))
  {
    GT_STORE_P(gen_ptr_00571ee0 , gen_tbl_004bdf30);
    gen_callee_a3228d_00360494(gen_arru8_00571ed8);
  }
  GT_STORE_P(object->f_20 , gen_arru8_00571ee0);
  gen_callee_e758e4_00318920(&object->f_28);
  object->f_14 = 0;
  object->f_4 = 0;
  object->f_0 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_24 = 0;
  object->f_18 = 0;
  object->f_2c = object->f_28;
  object->f_34 = 0;
  object->f_30 = 0;
  return;
}
