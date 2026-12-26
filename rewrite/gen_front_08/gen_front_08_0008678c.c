/* GT PSP EBOOT 0x0008678c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008678c(GenObj_front_08_arg0_70ce33 *object)
{
  GenObj_front_08_0008678c_ptr *entry;
  GenObj_front_08_0008678c_ptr2 *entry2;
  s32 offset;
  entry = gen_callee_0c0786_0035e344(0x120);
  GT_STORE_P(entry->f_0 , gen_tbl_004bda10);
  entry->f_4 = 0;
  gen_callee_147cd4_00086600(((void *) entry) + 8);
  offset = 3;
  entry2 = ((void *) entry) + 0x10;
  do
  {
    offset = offset + (-1);
    entry2->f_40 = 0;
    entry2->f_48 = 0;
    entry2->f_44 = 0;
    entry2 = ((void *) entry2) + 0x50;
  }
  while (offset != 0);
  gen_callee_35f4d7_003182bc(((void *) entry) + 0x100);
  entry->f_110 = 0;
  entry->f_114 = 0;
  entry->f_118 = 0;
  entry->f_11c = 0;
  GT_STORE_P(object->f_0_ptr1 , entry);
  if ((gen_u8_00571e70 == '\0') && ((offset = gen_callee_0e5a05_0036041c(gen_arrs8_00571e70), offset != 0)))
  {
    GT_STORE_P(gen_ptr_00571e80 , gen_tbl_004bdb18);
    gen_callee_a3228d_00360494(gen_arru8_00571e70);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00571e80);
  return;
}
