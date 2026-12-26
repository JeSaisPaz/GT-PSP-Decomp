/* GT PSP EBOOT 0x00385f70 - leaf helper */
#include "gen_bulk2_33_p.h"

u32 gen_33_p_00385f70(void *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00385f70 frame;
  GenObj_33_p_00385f70_ptr *entry;
  (void) value3;
  entry = gen_callee_00257c20(0x18, 4);
  gen_callee_0027c214(entry, value2);
  GT_STORE_P(entry->f_0 , gen_tbl_004d05c8);
  entry->f_14 = value4;
  GT_STORE_P(frame.f_30 , entry);
  gen_callee_00259414(frame.f_2c, &frame.f_30);
  gen_callee_002785c8(value, frame.f_2c);
  return gen_callee_002579ec(frame.f_2c);
}
