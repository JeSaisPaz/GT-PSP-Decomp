/* GT PSP EBOOT 0x00323fa8 - initialize a table row with its vtable and cleared handle */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00323fa8(GenObj_2c_p_arg0_f57dd7 *table_row)
{
  gen_callee_00323250(table_row);
  GT_STORE_P(table_row->f_0 , gen_tbl_004d5678);
  table_row->f_a4 = 0;
  return;
}
