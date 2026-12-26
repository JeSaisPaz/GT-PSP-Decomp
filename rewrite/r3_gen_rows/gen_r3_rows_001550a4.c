/* GT PSP EBOOT 0x001550a4 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_001550a4(GenObj_r3_rows_arg0_875032 *value)
{
  GenFrame_001550a4 frame;
  GenObj_r3_rows_001550a4_tmp *entry;
  u32 result;
  GenObj_r3_rows_001550a4_ptr *entry2;
  s32 offset;
  s32 state;
  state = value->f_8;
  if (0 < state)
  {
    offset = 0;
    do
    {
      entry = gen_callee2_00148f40(value, offset);
      if ((GT_LOAD_P(GenObj_r3_rows_GenObjNest_001550a4_1, entry->f_8) != 0) && ((entry = gen_callee_00148ff8(value, offset), GT_LOAD_P(GenObj_r3_rows_GenObjNest_001550a4_1, entry->f_8)->f_3 != '\x04')))
      {
        gen_callee_00155b58(entry);
        result = gen_callee_00154d40(value);
        gen_callee_001560d8(entry, frame.f_60, result);
        entry2 = GT_LOAD_P(GenObj_r3_rows_001550a4_ptr, value->f_1c);
        if (entry2 != 0)
        {
          GT_LOAD_FN(GenVfn_001550a4_1, GT_LOAD_P(GenVt_001550a4_ptr, entry2->f_0)->f_8)(entry2, offset, frame.f_60);
        }
      }
      offset = offset + 1;
    }
    while (state != offset);
  }
  return;
}
