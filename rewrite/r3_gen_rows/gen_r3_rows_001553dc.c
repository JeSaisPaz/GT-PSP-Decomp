/* GT PSP EBOOT 0x001553dc - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_001553dc(GenObj_r3_rows_arg0_bd4cc2 *value, s32 value2)
{
  GenObj_r3_rows_001553dc_ptr *entry;
  s32 state;
  s32 state2;
  if ((value2 < value->f_8) && ((-2) < value2))
  {
    state = value2;
    state2 = value2;
    if (value2 != (-1))
      goto label_1;
  }
  else
  {
    state = -1;
  }
  state2 = value->f_8 + (-1);
  if (state2 < 0)
  {
    return;
  }
  value2 = 0;
  label_1:
  do
  {
    entry = gen_callee_00155180(value, value2);
    value2 = value2 + 1;
    if (state == (-1))
    {
      gen_callee2_00332018(entry, 0, 0xd4);
    }
    entry->f_74 = 1;
    entry->f_9c = 0xffffffff;
    entry->f_0 = 0xffffffff;
    entry->f_76 = 0;
    entry->f_4 = 0xffffffff;
    entry->f_38 = 0xffffffff;
    entry->f_3c = 0xffffffff;
    entry->f_70 = 0xffffffff;
    entry->f_75 = 0;
    entry->f_77 = 0;
    entry->f_78 = 0;
    gen_callee_001553b8(entry);
  }
  while (value2 <= state2);

  return;
}
