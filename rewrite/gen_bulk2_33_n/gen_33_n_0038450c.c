/* GT PSP EBOOT 0x0038450c - leaf helper */
#include "gen_bulk2_33_n.h"

u32 gen_33_n_0038450c(void *value, u32 value2, u32 value3)
{
  GenFrame_0038450c frame;
  GenObj_33_n_0038450c_ptr *entry;
  entry = gen_callee_00257c20(0x18, 4);
  gen_callee_00282bdc(entry, value2);
  GT_STORE_P(entry->f_0 , gen_tbl_004d0658);
  entry->f_14 = value3;
  GT_STORE_P(frame.f_30 , entry);
  gen_callee_00259414(frame.f_2c, &frame.f_30);
  gen_callee_002785c8(value, frame.f_2c);
  return gen_callee_002579ec(frame.f_2c);
}
