/* GT PSP EBOOT 0x001bdab0 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bdab0(Arg0Object_3433d6 *value)
{
  void *aux_ptr;
  float value_f;
  value_f = GenBitsF32((u32) 0x3f800000);
  aux_ptr = ((void *) value) + 0x80;
  if (value->u8_c8 == '\0')
  {
    value_f = value->f32_a0;
    aux_ptr = ((void *) value) + 0x90;
  }
  FUN_b005_001bda1c(value_f, value, aux_ptr);
  return;
}
