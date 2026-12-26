/* GT PSP EBOOT 0x00150e80 - leaf helper */
#include "g2x_extra.h"
float gen_g2x_extra_00150e80(Arg0Object_f41834 *value)
{
  float *aux_ptr;
  s32 index;
  float value_f;
  float scale_f;
  value_f = GT_LOAD_P(LocalView_g2x_extra_NestedView_00150e80_1, value->ptr_8)->f32_780;
  scale_f = 1.0f;
  if ((value_f < gen_fdata_004ef414) && ((scale_f = 0.0f, gen_fdata_004ef408 < value_f)))
  {
    aux_ptr = (void *) gen_arrfloat_004ef410;
    index = 2;
    scale_f = GenBitsF32((u32) gen_data_004ef410);
    while (aux_ptr = (float *) (((u8 *) aux_ptr) + (-4)), (value_f < scale_f) && ((index = index + (-1), index != 0)))
    {
      scale_f = *aux_ptr;
    }

    scale_f = GenAddF(((float *) (void *) gen_arru8_004ef418)[index], GenMulF(GenSubF(value_f, ((float *) (void *) gen_arru8_004ef408)[index]), ((float *) (void *) gen_arru8_004ef424)[index]));
  }
  return scale_f;
}
