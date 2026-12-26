/* GT PSP EBOOT 0x00167750 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00167750(float fvalue, Arg1Object_f9b8ad *value2)
{
  Frame_00167750 frame;
  FUN_a67a_0016635c(value2, 0, 0, 0, frame.slot_30);
  value2->u32_e0 = value2->u32_e0 | 0x100000;
  value2->f32_c0 = GenMulF(frame.slot_30[0], fvalue);
  return;
}
