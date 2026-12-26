/* GT PSP EBOOT 0x00357e8c - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_33_retry_00357e8c(s32 value_word)
{
  s8 value = (s8) value_word;
  GenFrame_00357e8c frame;
  s8 word;
  GenObj_33_retry_00357e8c_tmp *entry;
  word = gen_u8_004dce0c;
  if ((value == '\0') && (gen_u8_004dce0c != '\0'))
  {
    gen_callee_7eabda_00357b0c(frame.f_30);
    GT_STORE_P(gen_ptr_0056e930 , gen_tbl_004d7df0);
    gen_u8_004dce0c = 0;
    gen_callee_07ad21_0035934c(gen_arrs32_0056e94c);
    GT_STORE_P(gen_ptr_0056e908 , gen_tbl_004d7df0);
    gen_callee_07ad21_0035934c(gen_arrs32_0056e924);
    GT_STORE_P(gen_ptr_0056e8e0 , gen_tbl_004d7df0);
    gen_callee_07ad21_0035934c(gen_arrs32_0056e8fc);
    entry = gen_callee_dbb57e_003756c4();
    gen_callee_bf4a3b_00450438(gen_arru32_0056e83c, entry->f_8, 0x10, 0x400);
    entry = gen_callee_dbb57e_003756c4();
    gen_callee_bf4a3b_00450438(gen_arru32_0056e798, entry->f_4, 8, 0x400);
    entry = gen_callee_dbb57e_003756c4();
    gen_callee_bf4a3b_00450438(gen_arru32_0056e6f4, entry->f_c, 0x10, 0x400);
    gen_callee_de4f4c_00450d44(gen_arru8_0056ea74, gen_arru8_0056e83c);
    gen_callee_de4f4c_00450d44(gen_arru8_0056eb04, gen_arru8_0056e798);
    gen_callee_de4f4c_00450d44(gen_arru8_0056e9e8, gen_arru8_0056e6f4);
    gen_callee_de4f4c_00450d44(gen_arru8_0056e95c, gen_arru8_0056e6f4);
    gen_callee_c4f3a9_00357714(frame.f_30);
    return (s8) (word);
  }
  return (s8) (gen_u8_004dce0c);
}
