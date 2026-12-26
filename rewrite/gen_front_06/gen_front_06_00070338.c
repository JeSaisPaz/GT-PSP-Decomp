/* GT PSP EBOOT 0x00070338 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00070338(GenObj_front_06_arg0_a04283 *object)
{
  GenObj_front_06_00070338_ptr *entry;
  GenObj_front_06_00070338_ptr2 *entry2;
  s32 offset;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  entry = gen_callee_0c0786_0035e344(0x28);
  GT_STORE_P(entry->f_0 , gen_tbl_004bbc50);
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
  GT_STORE_P(entry->f_0 , gen_tbl_004bbc10);
  entry->f_24 = entry->f_24 & 0xfffeffff;
  GT_STORE_P(object->f_c_ptr1 , entry);
  entry2 = gen_callee_0c0786_0035e344(0x10);
  GT_STORE_P(entry2->f_0_ptr1 , gen_tbl_004bbc90);
  entry2->f_4 = 1;
  GT_STORE_P(entry2->f_c_ptr1 , entry);
  entry2->f_8 = 1;
  GT_STORE_P(object->f_10_ptr1 , entry2);
  gen_callee_aceece_0038a380(&object->f_10, entry, entry);
  entry = gen_callee_0c0786_0035e344(0x68);
  GT_STORE_P(entry->f_0 , gen_tbl_004bbb30);
  offset = 2;
  entry2 = ((void *) entry) + 0xc;
  entry->f_4 = 0;
  entry->f_8 = 0;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(entry2->f_0 , gen_arru8_005712a4);
    entry2 = ((void *) entry2) + 4;
  }
  while (offset != 0);
  entry2 = ((void *) entry) + 20;
  offset = 2;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(entry2->f_0_ptr2 , 0);
    entry2->f_4 = 0;
    entry2 = ((void *) entry2) + 8;
  }
  while (offset != 0);
  entry->f_24_u8 = 0;
  entry->f_25 = 0;
  GT_STORE_P(entry->f_0 , gen_tbl_004bbaf0);
  entry->f_24 = entry->f_24 & 0xfffeffff;
  GT_STORE_P(object->f_14_ptr1 , entry);
  entry2 = gen_callee_0c0786_0035e344(0x10);
  entry2->f_4 = 1;
  GT_STORE_P(entry2->f_0_ptr1 , gen_tbl_004bbbb0);
  entry2->f_8 = 1;
  GT_STORE_P(entry2->f_c_ptr1 , entry);
  GT_STORE_P(object->f_18_ptr1 , entry2);
  gen_callee_aceece_0038a380(((void *) object) + 24, entry, entry);
  return;
}
