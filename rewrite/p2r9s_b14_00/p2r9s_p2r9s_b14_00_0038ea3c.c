/* GT PSP EBOOT 0x0038ea3c - leaf helper */
#include "p2r9s_b14_00.h"
void p2r9s_p2r9s_b14_00_0038ea3c(Arg0Object_0e669a *object, Arg1Object_0e669a *object2)
{
  float value_f;
  float *aux_ptr;
  float scale_f;
  float ratio_f;
  float factor_f;
  factor_f = object2->f32_0;
  ratio_f = object2->f32_4;
  do
  {
    aux_ptr = ((void *) object) + (-8);
    if ((*aux_ptr) <= factor_f)
    {
      if ((*aux_ptr) < factor_f)
      {
        object->f32_0 = factor_f;
        goto label_1;
      }
      scale_f = GenBitsF32((u32) ((u32 *) object)[-1]);
      if (gt_fpu_trunc_w(scale_f) <= gt_fpu_trunc_w(ratio_f))
      {
        object->f32_0 = factor_f;
        label_1:
        object->f32_4 = ratio_f;

        return;
      }
      value_f = *aux_ptr;
    }
    else
    {
      scale_f = GenBitsF32((u32) ((u32 *) object)[-1]);
      value_f = *aux_ptr;
    }
    object->f32_4 = scale_f;
    object->f32_0 = value_f;
    object = (void *) aux_ptr;
  }
  while (1);
}
