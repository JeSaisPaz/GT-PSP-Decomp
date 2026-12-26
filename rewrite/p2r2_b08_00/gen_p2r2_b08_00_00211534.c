/* GT PSP EBOOT 0x00211534 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00211534(Arg0Object_4a9f97 *value, Arg1Object_dcc0bc *object2)
{
  u8 *cursor;
  u32 word;
  float value_f;
  float scale_f;
  float ratio_f;
  cursor = GT_LOAD_P(void, value->voidptr_40);
  word = 0;
  if (GT_LOAD_P(void, value->voidptr_3c) != cursor)
  {
    value_f = *((float *) (cursor + (-0x10)));
    ratio_f = *((float *) (cursor + (-8)));
    if (0.0f < GenSubF(ratio_f, value_f))
    {
      scale_f = *((float *) (cursor + (-0xc)));
      if ((0.0f < GenSubF(*((float *) (cursor + (-4))), scale_f)) && ((word = 1, ((void *) (cursor + (-0x10))) != object2)))
      {
        object2->f32_c = *((float *) (cursor + (-4)));
        object2->f32_0 = value_f;
        object2->f32_4 = scale_f;
        object2->f32_8 = ratio_f;
      }
    }
  }
  return word;
}
