/* GT PSP EBOOT 0x0035d0c0 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_h_m_s_0035d0c0(GenObj_33_retry_arg0_00b51a *value)
{
  GenObj_33_retry_0035d0c0_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_retry_0035d0c0_ptr, value->f_8);
  if (entry == 0)
  {
    entry = gen_callee_0c0786_0035e344(200);
    GT_STORE_P(entry->f_0 , gen_tbl_004d77e0);
    entry->f_4 = 0;
    GT_STORE_P(entry->f_8_ptr1 , 0);
    GT_STORE_P(entry->f_c_ptr1 , 0);
    GT_STORE_P(entry->f_10_ptr1 , 0);
    GT_STORE_P(entry->f_14_ptr1 , 0);
    GT_STORE_P(entry->f_18_ptr1 , 0);
    GT_STORE_P(entry->f_1c_ptr1 , 0);
    GT_STORE_P(entry->f_20_ptr1 , 0);
    GT_STORE_P(entry->f_24_ptr1 , 0);
    GT_STORE_P(entry->f_28_ptr1 , 0);
    GT_STORE_P(entry->f_2c_ptr1 , 0);
    GT_STORE_P(entry->f_30_ptr1 , 0);
    GT_STORE_P(entry->f_34_ptr1 , 0);
    GT_STORE_P(entry->f_38_ptr1 , 0);
    GT_STORE_P(entry->f_3c_ptr1 , 0);
    GT_STORE_P(entry->f_40_ptr1 , 0);
    GT_STORE_P(entry->f_44_ptr1 , 0);
    GT_STORE_P(entry->f_48_ptr1 , 0);
    GT_STORE_P(entry->f_4c_ptr1 , 0);
    GT_STORE_P(entry->f_50_ptr1 , 0);
    GT_STORE_P(entry->f_54_ptr1 , 0);
    GT_STORE_P(entry->f_58_ptr1 , 0);
    GT_STORE_P(entry->f_5c_ptr1 , 0);
    GT_STORE_P(entry->f_60_ptr1 , 0);
    GT_STORE_P(entry->f_64_ptr1 , 0);
    GT_STORE_P(entry->f_68_ptr1 , 0);
    GT_STORE_P(entry->f_6c_ptr1 , 0);
    GT_STORE_P(entry->f_70_ptr1 , 0);
    GT_STORE_P(entry->f_74_ptr1 , 0);
    GT_STORE_P(entry->f_78_ptr1 , 0);
    GT_STORE_P(entry->f_7c_ptr1 , 0);
    GT_STORE_P(entry->f_80_ptr1 , 0);
    GT_STORE_P(entry->f_84_ptr1 , 0);
    GT_STORE_P(value->f_8_ptr1 , entry);
    GT_STORE_P(entry->f_88_ptr1 , 0);
    GT_STORE_P(entry->f_8c_ptr1 , 0);
    GT_STORE_P(entry->f_90_ptr1 , 0);
    GT_STORE_P(entry->f_94_ptr1 , 0);
    GT_STORE_P(entry->f_98_ptr1 , 0);
    GT_STORE_P(entry->f_9c_ptr1 , 0);
    GT_STORE_P(entry->f_a0_ptr1 , 0);
    GT_STORE_P(entry->f_a4_ptr1 , 0);
    GT_STORE_P(entry->f_a8_ptr1 , 0);
    GT_STORE_P(entry->f_ac_ptr1 , 0);
    GT_STORE_P(entry->f_b0_ptr1 , 0);
    GT_STORE_P(entry->f_b4_ptr1 , 0);
    GT_STORE_P(entry->f_b8_ptr1 , 0);
    GT_STORE_P(entry->f_bc_ptr1 , 0);
    GT_STORE_P(entry->f_c0_ptr1 , 0);
    entry->f_c4 = 0;
  }
  GT_STORE_P(entry->f_20 , gen_arru8_004b19a8);
  GT_STORE_P(entry->f_2c , gen_str_004b19b0);
  GT_STORE_P(entry->f_24 , gen_arru8_004b19ac);
  GT_STORE_P(entry->f_34 , gen_str_004b19c0);
  GT_STORE_P(entry->f_30 , gen_str_004b19b8);
  GT_STORE_P(entry->f_3c , gen_str_004b19d4);
  GT_STORE_P(entry->f_38 , gen_str_004b19c8);
  GT_STORE_P(entry->f_44 , gen_str_004b19e8);
  GT_STORE_P(entry->f_40 , gen_str_004b19e0);
  GT_STORE_P(entry->f_4c , gen_arru8_004b19f8);
  GT_STORE_P(entry->f_48 , gen_arru8_004b19f4);
  GT_STORE_P(entry->f_54 , gen_arru8_004b1a00);
  GT_STORE_P(entry->f_50 , gen_arru8_004b19fc);
  GT_STORE_P(entry->f_5c , gen_arru8_004b1a08);
  GT_STORE_P(entry->f_58 , gen_arru8_004b1a04);
  GT_STORE_P(entry->f_64 , gen_str_004b1a10);
  GT_STORE_P(entry->f_60 , gen_arru8_004b1a0c);
  GT_STORE_P(entry->f_6c , gen_str_004b1a24);
  GT_STORE_P(entry->f_68 , gen_str_004b1a18);
  GT_STORE_P(entry->f_78 , gen_arru8_004b1a38);
  GT_STORE_P(entry->f_70 , gen_str_004b1a2c);
  GT_STORE_P(entry->f_80 , gen_str_004b1a48);
  GT_STORE_P(entry->f_7c , gen_arru8_004b1a40);
  GT_STORE_P(entry->f_88 , gen_str_004b1a5c);
  GT_STORE_P(entry->f_84 , gen_str_004b1a50);
  GT_STORE_P(entry->f_c , gen_str_004b1990);
  GT_STORE_P(entry->f_14 , gen_str_004b199c);
  GT_STORE_P(entry->f_28 , gen_arru8_00491e00);
  GT_STORE_P(entry->f_8 , gen_str_004b1990);
  GT_STORE_P(entry->f_10 , gen_str_004b199c);
  GT_STORE_P(entry->f_18 , gen_arru8_00491e00);
  GT_STORE_P(entry->f_1c , gen_arru8_00491e00);
  GT_STORE_P(entry->f_74 , gen_arru8_004b1a34);
  GT_STORE_P(entry->f_8c , gen_str_004b1a64);
  GT_STORE_P(entry->f_c0 , gen_arru8_004b1aa4);
  GT_STORE_P(entry->f_90 , gen_str_004b1a70);
  GT_STORE_P(entry->f_94 , gen_arru8_004b1a7c);
  GT_STORE_P(entry->f_98 , gen_arru8_004b1a80);
  GT_STORE_P(entry->f_9c , gen_arru8_004b1a84);
  GT_STORE_P(entry->f_a0 , gen_arru8_004b1a88);
  GT_STORE_P(entry->f_a8 , gen_arru8_004b1a8c);
  GT_STORE_P(entry->f_ac , gen_arru8_004b1a90);
  GT_STORE_P(entry->f_b0 , gen_arru8_004b1a94);
  GT_STORE_P(entry->f_b4 , gen_arru8_004b1a98);
  GT_STORE_P(entry->f_a4 , gen_arru8_004b1a34);
  GT_STORE_P(entry->f_b8 , gen_arru8_004b1a9c);
  GT_STORE_P(entry->f_bc , gen_arru8_004b1aa0);
  return;
}
