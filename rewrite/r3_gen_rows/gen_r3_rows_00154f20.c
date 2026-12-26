/* GT PSP EBOOT 0x00154f20 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00154f20(GenObj_r3_rows_arg0_e72590 *value)
{
  GenFrame_00154f20 frame;
  GenObj_r3_rows_00154f20_tmp *entry;
  s32 state;
  u32 result;
  GenObj_r3_rows_00154f20_ptr *entry2;
  s32 offset;
  s32 state2;
  state2 = value->f_8;
  if (0 < state2)
  {
    offset = 0;
    do
    {
      entry = gen_callee2_00148f40(value, offset);
      if ((GT_LOAD_P(GenObj_r3_rows_GenObjNest_00154f20_1, entry->f_8) != 0) && ((entry = gen_callee_00148ff8(value, offset), GT_LOAD_P(GenObj_r3_rows_GenObjNest_00154f20_1, entry->f_8)->f_3 == '\x04')))
      {
        entry2 = GT_LOAD_P(GenObj_r3_rows_00154f20_ptr, value->f_1c);
        if ((entry2 != 0) && ((state = GT_LOAD_FN(GenVfn_00154f20_1, GT_LOAD_P(GenVt_00154f20_ptr, entry2->f_0)->f_c)(entry2, offset, frame.f_60), state != 0)))
        {
          result = gen_callee_00154d40(value);
          gen_callee_00155c9c(entry, frame.f_60, result);
        }
        result = gen_callee_00154d40(value);
        gen_callee_001562f8(entry, result);
      }
      offset = offset + 1;
    }
    while (state2 != offset);
  }
  return;
}
