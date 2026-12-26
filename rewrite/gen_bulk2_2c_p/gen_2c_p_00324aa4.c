/* GT PSP EBOOT 0x00324aa4 - configure a table row with four limits and rebuild it */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00324aa4(GenObj_2c_p_arg0_35e44f *table_row, u32 first_setting, u32 second_setting, u32 third_setting, u32 rebuild_flags)
{
  table_row->f_8c = rebuild_flags;
  table_row->f_68 = first_setting;
  table_row->f_6c = second_setting;
  table_row->f_88 = third_setting;
  return gen_callee_00324768(table_row);
}
