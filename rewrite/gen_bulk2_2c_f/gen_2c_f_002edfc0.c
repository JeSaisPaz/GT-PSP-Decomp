/* GT PSP EBOOT 0x002edfc0 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002edfc0(GenObj_2c_f_arg0_11d592 *object)
{
  GenObj_2c_f_002edfc0_tmp *entry;
  GenObj_2c_f_002edfc0_ptr *entry2;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004d3000);
  entry = gen_callee_0035e344(0x330);
  entry->f_4 = 0;
  offset = 0x20;
  entry2 = (void *) (((void *) entry) + 0x18);
  entry->f_8 = 0;
  entry->f_c = 0;
  entry->f_10 = 0;
  entry->f_14 = 0;
  do
  {
    offset = offset + (-1);
    entry2->f_0 = 0;
    entry2->f_4 = 0;
    entry2->f_8 = 0;
    entry2 = ((void *) entry2) + 0x14;
  }
  while (offset != 0);
  entry->f_2ac = 0xffffffff;
  entry->f_313 = 1;
  GT_STORE_P(entry->f_320 , gen_tbl_004b0aa8);
  entry->f_298 = 0;
  entry->f_29c = 0;
  entry->f_2a0 = 0;
  entry->f_2a4 = 0;
  entry->f_2a8 = 0;
  entry->f_2b0 = 0;
  entry->f_2b4 = 0;
  entry->f_2b8 = 0;
  entry->f_2bc = 0;
  entry->f_310 = 0;
  entry->f_311 = 1;
  entry->f_312 = 1;
  entry->f_31c = 0;
  entry->f_318 = 0;
  entry->f_314 = 0;
  GT_STORE_P(object->f_4 , entry);
  if ((gen_u8_00573270 == '\0') && ((entry = gen_callee_0036041c(gen_arrs8_00573270), entry != 0)))
  {
    GT_STORE_P(gen_ptr_00573278 , gen_tbl_004d3018);
    gen_callee_00360494(gen_arru8_00573270);
  }
  GT_STORE_P(object->f_8 , gen_arru8_00573278);
  return;
}
