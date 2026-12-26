/* GT PSP EBOOT 0x00313b84 - leaf helper */
#include "gen_bulk2_2c_l.h"

GenObj_2c_l_00313b84_tmp *gen_2c_l_00313b84(void)
{
  GenObj_2c_l_00313b84_ptr *entry;
  GenObj_2c_l_00313b84_tmp *entry2;
  entry2 = 0;
  gen_callee_00330888(gen_arru8_0055ebec);
  entry = GT_LOAD_P(void, gen_ptr_0055ec7c);
  if (GT_LOAD_P(void, gen_ptr_0055ec7c) != 0)
  {
    gen_callee_0031bc48(gen_arru8_0055ec78, GT_LOAD_P(void, gen_ptr_0055ec7c));
    entry2 = GT_LOAD_P(GenObj_2c_l_00313b84_tmp, entry->f_0);
  }
  gen_callee_00330b24(gen_arru32_0055ebec);
  if (entry2 != 0)
  {
    gen_callee_00313a20(entry2);
    GT_STORE_P(entry2->f_30 , gen_code_00313a80);
    entry2->f_34 = 0;
  }
  return entry2;
}
