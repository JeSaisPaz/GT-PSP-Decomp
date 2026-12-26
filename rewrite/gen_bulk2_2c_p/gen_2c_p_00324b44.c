/* GT PSP EBOOT 0x00324b44 - construct a table row with its vtable and four settings */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00324b44(GenObj_2c_p_arg0_f57dd7 *table_entry, u32 flags, u32 first_value, u32 second_value, u32 third_value)
{
  gen_callee_00323250(table_entry);
  GT_STORE_P(table_entry->f_0 , gen_tbl_004d5678);
  table_entry->f_a4 = 0;
  return gen_callee_00324aa4(table_entry, flags, first_value, second_value, third_value);
}
