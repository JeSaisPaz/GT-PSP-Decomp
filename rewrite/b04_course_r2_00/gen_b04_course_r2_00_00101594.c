/* GT PSP EBOOT 0x00101594 - leaf helper */
#include "b04_course_r2_00.h"
s32 gen_b04_course_r2_00_00101594(Arg4Object_c76783 *object, Arg4Object_c76783 *object2, Arg4Object_c76783 *object3, Arg4Object_c76783 *object4, Arg4Object_c76783 *object5, Arg4Object_c76783 *object6)
{
  s32 result;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  float offset_f;
  float limit_f;
  float range_f;
  float amount_f;
  float gain_f;
  float output_f;
  float output_f_1;
  float output_f_2;
  float output_f_3;
  float output_f_4;
  range_f = object5->f32_0;
  ratio_f = object3->f32_0;
  limit_f = object5->f32_8;
  weight_f = GenSubF(range_f, ratio_f);
  scale_f = object3->f32_8;
  amount_f = object4->f32_0;
  offset_f = object4->f32_8;
  factor_f = GenSubF(limit_f, scale_f);
  output_f_2 = GenSubF(object6->f32_0, amount_f);
  output_f_4 = GenSubF(object6->f32_8, offset_f);
  if (weight_f == 0.0f)
  {
    if (factor_f != 0.0f)
    {
      delta_f = object2->f32_0;
      goto label_1;
    }
    if (output_f_2 != 0.0f)
    {
      delta_f = object2->f32_0;
      goto label_1;
    }
    if (output_f_4 == 0.0f)
    {
      return 0;
    }
  }
  delta_f = object2->f32_0;
  label_1:
  time_f = object2->f32_8;

  rate_f = GenSubF(delta_f, ratio_f);
  level_f = GenSubF(time_f, scale_f);
  gain_f = GenSubF(GenMulF(weight_f, level_f), GenMulF(factor_f, rate_f));
  result = 0;
  if (gain_f <= 0.0f)
  {
    ratio_f = GenSubF(amount_f, ratio_f);
    scale_f = GenSubF(offset_f, scale_f);
    output_f_3 = GenSubF(GenMulF(level_f, ratio_f), GenMulF(rate_f, scale_f));
    output_f = GenSubF(object6->f32_0, range_f);
    if (((0.0f <= output_f_3) && ((output_f_1 = GenSubF(object6->f32_8, limit_f), GenSubF(GenMulF(GenSubF(time_f, limit_f), output_f), GenMulF(GenSubF(delta_f, range_f), output_f_1)) <= 0.0f))) && ((output_f = GenSubF(output_f, ratio_f), 0.0f <= GenSubF(GenMulF(output_f_2, GenSubF(time_f, offset_f)), GenMulF(output_f_4, GenSubF(delta_f, amount_f))))))
    {
      output_f_1 = GenSubF(output_f_1, scale_f);
      offset_f = GenSubF(GenMulF(level_f, output_f), GenMulF(rate_f, output_f_1));
      if ((weight_f == 0.0f) && (factor_f == 0.0f))
      {
        object->f32_0 = GenDivF(GenNegF(output_f_3), offset_f);
        object->f32_4 = GenDivF(offset_f, GenSubF(GenMulF(scale_f, output_f), GenMulF(ratio_f, output_f_1)));
      }
      else
      {
        scale_f = GenSubF(GenMulF(weight_f, scale_f), GenMulF(factor_f, ratio_f));
        limit_f = GenAddF(offset_f, scale_f);
        ratio_f = GenSqrtF(GenAddF(GenMulF(limit_f, limit_f), GenMulF(GenMulF(GenSubF(GenMulF(factor_f, output_f), GenMulF(weight_f, output_f_1)), output_f_3), 4.0f)));
        object->f32_4 = GenDivF(GenMulF(output_f_3, -2.0f), GenSubF(limit_f, ratio_f));
        object->f32_0 = GenDivF(GenAddF(gain_f, gain_f), GenSubF(GenSubF(scale_f, offset_f), ratio_f));
      }
      ratio_f = object->f32_4;
      scale_f = object->f32_0;
      result = 1;
      object->f32_8 = GenSubF(object2->f32_4, GenAddF(GenAddF(GenAddF(GenMulF(GenMulF(GenSubF(1.0f, scale_f), GenSubF(1.0f, ratio_f)), object3->f32_4), GenMulF(GenMulF(scale_f, GenSubF(1.0f, ratio_f)), object4->f32_4)), GenMulF(GenMulF(GenSubF(1.0f, scale_f), ratio_f), object5->f32_4)), GenMulF(GenMulF(scale_f, ratio_f), object6->f32_4)));
    }
  }
  return result;
}
