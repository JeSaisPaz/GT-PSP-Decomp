/* GT PSP EBOOT 0x0013D978 - compute two scaled floats from record byte +3 and input. */
#include "r3_batch.h"

void batch_0013d978_compute_pair(float input, R3DriveForces *object, const R3SetupByte3 *record, u32 flag)
{
  const float quarter = r3b_bitsf(0x3E800000u);
  const float rate = r3b_bitsf(0x411CCCCDu);
  float first = gt_fpu_mul(gt_fpu_cvt_s_w((s32) record->value_03), quarter);
  float third = gt_fpu_mul(first, input);
  float second = gt_fpu_mul(gt_fpu_mul(gt_fpu_cvt_s_w((s32) record->value_03), quarter), rate);
  float scaled = gt_fpu_mul(input, second);
  object->force_40 = first;
  object->force_44 = second;
  if (flag != 0u)
  {
    object->force_44 = scaled;
    object->force_40 = third;
  }
}


