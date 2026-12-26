/* GT PSP EBOOT 0x0010c6a4 - leaf helper */
#include "p2r3_b04_00.h"
void gen_p2r3_b04_00_0010c6a4(void)
{
  s8 state;
  float *aux_ptr;
  s8 *temp_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  s32 stride;
  float value_f;
  float scale_f;
  stride = 0;
  distance = 0;
  delta = 0;
  scale_f = 0.05f;
  do
  {
    temp_ptr = (void *) (((u8 *) gen_arrs8_004d981c) + delta);
    aux_ptr = (void *) (gen_arru8_004e5fa8 + distance);
    offset = 0;
    do
    {
      state = *temp_ptr;
      offset = offset + 1;
      temp_ptr = (void *) (((u8 *) temp_ptr) + 1);
      value_f = GenBitsF32((u32) 0);
      if ((-100) < state)
      {
        value_f = FUN_00380954(GenMulF(GenMulF(gt_fpu_cvt_s_w((s32) state), scale_f), 2.3025851f));
      }
      *aux_ptr = value_f;
      aux_ptr = (void *) (((u8 *) aux_ptr) + 4);
    }
    while (offset != 0x18);
    stride = stride + 1;
    delta = delta + 0x18;
    distance = distance + 0x60;
  }
  while (stride != 5);
  return;
}
