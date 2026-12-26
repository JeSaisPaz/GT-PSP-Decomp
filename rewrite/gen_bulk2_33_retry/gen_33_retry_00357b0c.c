/* GT PSP EBOOT 0x00357b0c - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_00357b0c(void)
{
  GenVtObj_33_retry_004d7d94 *entry;
  u32 word;
  entry = gen_callee_abcaed_0035c804(GT_LOAD_P(void, gen_ptr_004b2260), 1);
  if (entry == 0)
  {
    gen_u8_004dce0c = 1;
    entry = gen_callee_dbb57e_003756c4();
    word = entry->f_8;
    gen_data_0056e934 = 0;
    gen_data_0056e938 = 0;
    gen_data_0056e93c = 0;
    gen_data_0056e940 = 0;
    gen_data_0056e944 = 0;
    gen_data_0056e948 = 0;
    GT_STORE_P(gen_ptr_0056e930 , gen_tbl_004d7df0);
    gen_callee_1a874d_0035a0ec(gen_arru32_0056e94c);
    gen_data_0056e954 = 0xffffffff;
    GT_STORE_P(gen_ptr_0056e930 , gen_tbl_004d7d28);
    gen_data_0056e950 = word;
    entry = gen_callee_dbb57e_003756c4();
    word = entry->f_4;
    gen_data_0056e90c = 0;
    gen_data_0056e910 = 0;
    gen_data_0056e914 = 0;
    gen_data_0056e918 = 0;
    gen_data_0056e91c = 0;
    gen_data_0056e920 = 0;
    GT_STORE_P(gen_ptr_0056e908 , gen_tbl_004d7df0);
    gen_callee_1a874d_0035a0ec(gen_arru32_0056e924);
    gen_data_0056e92c = 0xffffffff;
    GT_STORE_P(gen_ptr_0056e908 , gen_tbl_004d7d28);
    gen_data_0056e928 = word;
    entry = gen_callee_dbb57e_003756c4();
    word = entry->f_c;
    gen_data_0056e8e4 = 0;
    gen_data_0056e8e8 = 0;
    gen_data_0056e8ec = 0;
    gen_data_0056e8f0 = 0;
    gen_data_0056e8f4 = 0;
    gen_data_0056e8f8 = 0;
    GT_STORE_P(gen_ptr_0056e8e0 , gen_tbl_004d7df0);
    gen_callee_1a874d_0035a0ec(gen_arru32_0056e8fc);
    gen_data_0056e904 = 0xffffffff;
    GT_STORE_P(gen_ptr_0056e8e0 , gen_tbl_004d7d28);
    gen_data_0056e900 = word;
    gen_callee_e8edb1_00361660(gen_arru32_0056ea74);
    GT_STORE_P(gen_ptr_0056ea70 , gen_tbl_004d7d94);
    gen_data_0056eae4 = 0;
    gen_u8_0056eae8 = 0;
    gen_u8_0056eae9 = 0;
    gen_data_0056eaec = 0;
    gen_data_0056eaf0 = 0;
    gen_data_0056eaf4 = 0;
    gen_data_0056eaf8 = 0;
    GT_STORE_P(gen_ptr_0056ea74 , gen_tbl_004d7da8);
    gen_callee_1765bd_00450a7c(gen_arru8_0056ea74, gen_arru8_0056e930);
    gen_callee_e8edb1_00361660(gen_arru32_0056eb04);
    GT_STORE_P(gen_ptr_0056eb04 , gen_tbl_004d7188);
    GT_STORE_P(gen_ptr_0056eafc , gen_tbl_004d7174);
    gen_data_0056eb00 = 0;
    GT_STORE_P(gen_ptr_0056eb74 , 0);
    gen_u8_0056eb78 = 0;
    gen_u8_0056eb79 = 0;
    gen_data_0056eb7c = 0;
    gen_data_0056eb80 = 0;
    gen_data_0056eb84 = 0;
    gen_data_0056eb88 = 0;
    gen_callee_1765bd_00450a7c(gen_arru8_0056eb04, gen_arru8_0056e908);
    gen_callee_e8edb1_00361660(gen_arru32_0056e9e8);
    GT_STORE_P(gen_ptr_0056e9e8 , gen_tbl_004d7da8);
    GT_STORE_P(gen_ptr_0056e9e4 , gen_tbl_004d7d94);
    gen_data_0056ea58 = 0;
    gen_u8_0056ea5c = 0;
    gen_u8_0056ea5d = 0;
    gen_data_0056ea60 = 0;
    gen_data_0056ea64 = 0;
    gen_data_0056ea68 = 0;
    gen_data_0056ea6c = 0;
    gen_callee_1765bd_00450a7c(gen_arru8_0056e9e8, gen_arru8_0056e8e0);
    gen_callee_e8edb1_00361660(gen_arru32_0056e95c);
    GT_STORE_P(gen_ptr_0056e958 , gen_tbl_004d7d94);
    gen_data_0056e9cc = 0;
    gen_u8_0056e9d0 = 0;
    gen_u8_0056e9d1 = 0;
    gen_data_0056e9d4 = 0;
    gen_data_0056e9d8 = 0;
    gen_data_0056e9dc = 0;
    gen_data_0056e9e0 = 0;
    GT_STORE_P(gen_ptr_0056e95c , gen_tbl_004d7da8);
    gen_callee_1765bd_00450a7c(gen_arru8_0056e95c, gen_arru8_0056e8e0);
    GT_STORE_P(gen_ptr_0056eb74 , gen_arru8_0056ea70);
    gen_data_0056e9f4 = 0x2000;
    gen_callee_112589_0035c85c(GT_LOAD_P(void, gen_ptr_004b2260), 1);
    return;
  }
  return;
}
