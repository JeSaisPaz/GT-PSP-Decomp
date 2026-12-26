/* GT PSP EBOOT 0x001c9978 - leaf helper */
#include "b07_proj_r2_00.h"
#include "../include/gt_fpu.h"
float gen_b07_proj_r2_00_001c9978(Arg0Object_8d9149 *value)
{
  Frame_001c9978 frame;
  u32 *aux_ptr;
  u32 *temp_ptr;
  temp_ptr = frame.slot_20;
  aux_ptr = (u32 *) 0;
  if (value->s32_120 != 0)
  {
    temp_ptr = 0;
    aux_ptr = frame.slot_20;
  }
  FUN_294a_0016635c(value, 0, 0, aux_ptr, temp_ptr);
  return gt_fpu_from_bits(frame.slot_20[0]);
}
