/* GT PSP EBOOT 0x0035c910 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_0035c910(GenObj_33_retry_arg0_8b9bb0 *value)
{
  u32 word;
  GenObj_33_retry_0035c910_tmp2 *entry;
  u8 *handle;
  GenObj_33_retry_0035c910_ptr2 *entry2;
  GenObj_33_retry_0035c910_tmp3 *entry3;
  s32 offset;
  entry2 = (void *) GT_LOAD_P(GenObj_33_retry_0035c910_tmp2, value->f_8);
  if (entry2 == 0)
  {
    entry2 = gen_callee_0c0786_0035e344(0x44);
    entry2->f_11 = 0;
    entry2->f_12 = 0;
    entry2->f_30 = 0;
    entry2->f_34 = 0;
    GT_STORE_P(entry2->f_0 , gen_tbl_004d7ab8);
    entry2->f_4 = 0;
    entry2->f_8 = 0;
    entry2->f_c = 0;
    entry2->f_10 = 0;
    entry2->f_14 = 0;
    entry2->f_18 = 0;
    entry2->f_1c = 0;
    entry2->f_20 = 0;
    entry2->f_24 = 0;
    entry2->f_28 = 0;
    entry2->f_2c = 0;
    entry2->f_43 = 0;
    GT_STORE_P(value->f_8_ptr1 , (void *) entry2);
  }
  entry2->f_11 = 0x2e;
  GT_LOAD_P(GenObj_33_retry_0035c910_tmp2, value->f_8)->f_12 = 0x2c;
  entry = GT_LOAD_P(GenObj_33_retry_0035c910_tmp2, value->f_8);
  entry->f_30 = gen_data_00491ff4;
  word = gen_data_00491ff4;
  offset = 0;
  entry3 = (void *) GT_LOAD_P(GenObj_33_retry_0035c910_tmp2, value->f_8);
  GT_STORE_P(entry->f_24 , gen_arru8_00491df8);
  entry3->f_34 = word;
  GT_STORE_P(entry->f_8 , gen_arru8_00491df8);
  entry->f_c = 0;
  GT_STORE_P(entry->f_14 , gen_arru8_00491df8);
  entry->f_18 = 0;
  GT_STORE_P(entry->f_1c , gen_arru8_00491df8);
  entry->f_20 = 0;
  entry->f_28 = 0;
  entry->f_2c = 0;
  do
  {
    handle = ((void *) GT_LOAD_P(void, gen_ptr_004dce18)) + offset;
    entry = ((void *) GT_LOAD_P(GenObj_33_retry_0035c910_tmp2, value->f_8)) + offset;
    offset = offset + 1;
    entry->f_38 = *handle;
  }
  while (offset != 0xb);
  return;
}
