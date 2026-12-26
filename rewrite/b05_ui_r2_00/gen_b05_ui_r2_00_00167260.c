/* GT PSP EBOOT 0x00167260 - leaf helper */
#include "b05_ui_r2_00.h"
Arg0Object_dcc0bc *gen_b05_ui_r2_00_00167260(Arg0Object_dcc0bc *object, Arg1Object_3fcf0f *value2)
{
  Frame_00167260 frame;
  float *aux_ptr;
  float value_f;
  FUN_b940_0016635c(value2, 0, 0, &frame.slot_20, frame.slot_1c);
  object->f32_0 = 0.0f;
  object->f32_4 = 0.0f;
  object->f32_8 = frame.slot_20;
  object->f32_c = frame.slot_1c[0];
  aux_ptr = (void *) GT_LOAD_P(Arg0Object_dcc0bc, value2->ptr_d0);
  if (aux_ptr != 0)
  {
    if (frame.slot_20 <= 0.0f)
    {
      if (frame.slot_1c[0] <= 0.0f)
      {
        return object;
      }
      value_f = *aux_ptr;
    }
    else
    {
      value_f = *aux_ptr;
    }
    object->f32_0 = GenMulF(frame.slot_20, value_f);
    object->f32_4 = GenMulF(GT_LOAD_P(Arg0Object_dcc0bc, value2->ptr_d0)->f32_4, frame.slot_1c[0]);
    object->f32_8 = GenMulF(GT_LOAD_P(Arg0Object_dcc0bc, value2->ptr_d0)->f32_8, frame.slot_20);
    object->f32_c = GenMulF(GT_LOAD_P(Arg0Object_dcc0bc, value2->ptr_d0)->f32_c, frame.slot_1c[0]);
  }
  return object;
}
