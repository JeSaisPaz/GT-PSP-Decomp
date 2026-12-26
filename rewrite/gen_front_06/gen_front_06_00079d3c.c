/* GT PSP EBOOT 0x00079d3c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00079d3c(GenObj_front_06_arg0_a9030b *value, u32 value2)
{
  GenObj_front_06_00079d3c_ptr *entry;
  GenObj_front_06_00079d3c_ptr2 *entry2;
  s32 offset;
  value->f_50 = 0;
  value->f_54 = 0;
  entry = gen_callee_0c0786_0035e344(0x28);
  GT_STORE_P(entry->f_0 , gen_tbl_004bcf88);
  entry2 = ((void *) entry) + 0xc;
  entry->f_4 = 0;
  offset = 2;
  entry->f_8 = 0;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(entry2->f_0 , gen_arru8_005712a4);
    entry2 = (void *) (&entry2->f_4);
  }
  while (offset != 0);
  entry2 = ((void *) entry) + 0x14;
  offset = 2;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(entry2->f_0_ptr2 , 0);
    entry2->f_4 = 0;
    entry2 = (void *) (&entry2->f_8);
  }
  while (offset != 0);
  entry->f_24_u8 = 0;
  entry->f_25 = 0;
  entry->f_24 = entry->f_24 & 0xfffeffff;
  GT_STORE_P(value->f_58_ptr1 , entry);
  entry2 = gen_callee_0c0786_0035e344(0x10);
  entry2->f_4 = 1;
  GT_STORE_P(entry2->f_c_ptr1 , entry);
  GT_STORE_P(entry2->f_0_ptr1 , gen_tbl_004bcfc8);
  entry2->f_8 = 1;
  GT_STORE_P(value->f_5c_ptr1 , entry2);
  gen_callee_aceece_0038a380(&value->f_5c, entry, entry);
  value->f_60 = value2;
  return;
}
