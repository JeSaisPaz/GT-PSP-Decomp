/* GT PSP EBOOT 0x003f9550 - leaf helper */
#include "gen_bulk2_3d_l.h"

void gen_3d_l_003f9550(void *value, u32 value2, u32 value3)
{
  GenFrame_003f9550 frame;
  GenObj_3d_l_003f9550_ptr *entry;
  entry = gen_callee_00257c20(0x18, 4);
  gen_callee_00282bdc(entry, value2);
  GT_STORE_P(entry->f_0 , gen_tbl_004cada8);
  entry->f_14 = value3;
  GT_STORE_P(frame.f_30 , entry);
  gen_callee_00259414(frame.f_2c, &frame.f_30);
  gen_callee_002785c8(value, frame.f_2c);
  gen_callee_002579ec(frame.f_2c);
  return;
}
