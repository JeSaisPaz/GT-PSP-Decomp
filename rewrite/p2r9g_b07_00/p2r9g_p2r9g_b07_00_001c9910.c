/* GT PSP EBOOT 0x001c9910 - leaf helper */
#include "p2r9g_b07_00.h"
float p2r9g_p2r9g_b07_00_001c9910(Arg0Object_0770c1 *value)
{
  Frame_001c9910 frame;
  float *aux_ptr;
  float *temp_ptr;
  aux_ptr = (void *) frame.slot_20;
  temp_ptr = (float *) 0;
  if (value->s32_120 != 0)
  {
    aux_ptr = (float *) ((__INTPTR_TYPE__) GenBitsF32((u32) 0));
    temp_ptr = (void *) frame.slot_20;
  }
  FUN_0016635c(value, 0, 0, aux_ptr, temp_ptr);
  return GenAddF(frame.slot_20[0], GenMulF(value->f32_124, -2.0f));
}
