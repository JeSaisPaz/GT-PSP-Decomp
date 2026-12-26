/* GT PSP EBOOT 0x003555c8 - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_003555c8(Arg0Object_a95de7 *value)
{
  u16 word;
  LocalView_g2m_b13_003555c8_ptr *object_ptr;
  s32 offset;
  s32 delta;
  word = value->u16_ae;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b13_003555c8_ptr, value->ptr_5c);
  delta = gt_fpu_trunc_w(GenMulF(GenAddF(value->f32_158, GenMulF(value->f32_150, value->f32_160)), gen_fdata_004b2208));
  offset = gt_fpu_trunc_w(GenMulF(GenAddF(value->f32_154, GenMulF(value->f32_14c, value->f32_15c)), gen_fdata_004b2208));
  if (0xf < delta)
  {
    delta = 0xf;
  }
  if (0xf < offset)
  {
    offset = 0xf;
  }
  object_ptr->u32_0 = (((offset + (-8)) + ((u32) value->u16_ac)) & 0xffff) | 0x4c000000;
  object_ptr->u32_4 = (((delta + (-8)) + ((u32) word)) & 0xffff) | 0x4d000000;
  GT_STORE_P(value->ptr_5c , (void *) (((void *) object_ptr) + 8));
  return;
}
