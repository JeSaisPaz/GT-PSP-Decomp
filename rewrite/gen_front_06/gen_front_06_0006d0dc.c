/* GT PSP EBOOT 0x0006d0dc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006d0dc(GenObj_front_06_arg0_d7833e *object)
{
  GenObj_front_06_0006d0dc_tmp *entry;
  GenObj_front_06_0006d0dc_tmp2 *entry2;
  s32 offset;
  gen_callee_86b8b5_0007a1e0(object);
  GT_STORE_P(object->f_0 , gen_tbl_004bb948);
  entry = gen_callee_0c0786_0035e344(0xc0);
  entry->f_80 = 0;
  entry2 = ((void *) entry) + 0x98;
  offset = 2;
  entry->f_84 = 0;
  GT_STORE_P(entry->f_88 , gen_arru8_005712a4);
  entry->f_8c = 0;
  entry->f_90 = 0;
  entry->f_94 = 0;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(entry2->f_8 , gen_arru8_005712a4);
    entry2 = ((void *) entry2) + 0xc;
  }
  while (offset != (-1));
  gen_callee_ca6122_0034a648(entry);
  gen_callee_ca6122_0034a648(((void *) entry) + 0x40);
  offset = 0;
  entry2 = (void *) entry;
  do
  {
    offset = offset + 1;
    entry2->f_98 = 0;
    entry2 = ((void *) entry2) + 0xc;
  }
  while (offset != 3);
  GT_STORE_P(object->f_c_ptr1 , entry);
  if ((gen_u8_00571360 == '\0') && ((entry = gen_callee_156196_0036041c(gen_arrs8_00571360), entry != 0)))
  {
    GT_STORE_P(gen_ptr_00571368 , gen_tbl_004bb970);
    gen_callee_a3228d_00360494(gen_arru8_00571360);
  }
  GT_STORE_P(object->f_10 , gen_arru8_00571368);
  return;
}
