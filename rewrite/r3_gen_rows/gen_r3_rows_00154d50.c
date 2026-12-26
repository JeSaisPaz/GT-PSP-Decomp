/* GT PSP EBOOT 0x00154d50 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00154d50(GenObj_r3_rows_arg0_5a49c7 *value, u32 value2)
{
  GenFrame_00154d50 frame;
  GenObj_r3_rows_00154d50_tmp *entry;
  GenObj_r3_rows_00154d50_ptr *entry2;
  entry = gen_callee3_00148ff8(value, value2);
  if ((GT_LOAD_P(GenObj_r3_rows_GenObjNest_00154d50_1, entry->f_8)->f_3 != '\x04') && ((entry2 = GT_LOAD_P(GenObj_r3_rows_00154d50_ptr, value->f_1c), entry2 != 0)))
  {
    frame.f_50 = 0xffffffff;
    frame.f_4c = 0;
    frame.f_48 = 0;
    frame.f_44 = 0;
    frame.f_40 = 0;
    frame.f_3c = 0;
    frame.f_38 = 0;
    frame.f_34 = 0;
    frame.f_30 = 0;
    frame.f_2c = 0;
    frame.f_28 = 0;
    frame.f_24 = 0;
    frame.f_20 = 0;
    GT_LOAD_FN(GenVfn_00154d50_1, GT_LOAD_P(GenVt_00154d50_ptr, entry2->f_0)->f_8)(entry2, value2, &frame.f_50);
  }
  gen_callee_001553dc(value, value2);
  return;
}
