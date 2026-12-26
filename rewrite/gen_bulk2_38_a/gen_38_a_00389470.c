/* GT PSP EBOOT 0x00389470 - leaf helper */
#include "gen_bulk2_38_a.h"

u32 gen_38_a_00389470(void *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00389470 frame;
  GenObj_38_a_00389470_ptr *entry;
  (void) value2;
  (void) value3;
  gen_callee_00265b3c(frame.f_28, gt_ptr_from_u32(value2));
  entry = gen_callee_00257c20(0x18, 4);
  gen_callee_00294220(entry, frame.f_28);
  GT_STORE_P(entry->f_0 , gen_tbl_004bab68);
  entry->f_14 = value4;
  gen_callee_00265d68(frame.f_28);
  GT_STORE_P(frame.f_30 , entry);
  gen_callee_00259414(frame.f_2c, &frame.f_30);
  gen_callee_002785c8(value, frame.f_2c);
  return gen_callee_002579ec(frame.f_2c);
}
