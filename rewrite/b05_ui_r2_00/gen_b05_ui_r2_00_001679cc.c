/* GT PSP EBOOT 0x001679cc - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001679cc(float fvalue, Arg1Object_58dfac *value2)
{
  Frame_001679cc frame;
  FUN_91ba_0016635c(value2, 0, 0, frame.slot_30, 0);
  value2->u32_e0 = value2->u32_e0 | 0x100000;
  value2->f32_bc = GenMulF(frame.slot_30[0], fvalue);
  return;
}
