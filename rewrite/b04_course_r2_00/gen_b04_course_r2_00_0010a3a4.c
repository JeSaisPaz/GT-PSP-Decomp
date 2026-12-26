/* GT PSP EBOOT 0x0010a3a4 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010a3a4(float fvalue, float fvalue2, float fvalue3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  Frame_0010a3a4 frame;
  float *aux_ptr;
  float value_f;
  frame.slot_20[0] = fvalue3;
  aux_ptr = frame.slot_20;
  frame.slot_30[0] = 0.99f;
  if (!((fvalue3) < (0.99f)))
  {
    aux_ptr = frame.slot_30;
  }
  value_f = -1e+06f;
  if (value4 == '\0')
  {
    value_f = fvalue;
  }
  FUN_00353d90(value_f, GenDivF(GenSubF(fvalue2, GenMulF(value_f, *aux_ptr)), GenSubF(1.0f, *aux_ptr)));
  return;
}
