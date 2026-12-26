/* GT PSP EBOOT 0x00103874 - leaf helper */
#include "b04_course_r2_00.h"
float gen_b04_course_r2_00_00103874(float fvalue, s32 *object2)
{
  s32 offset;
  s32 word;
  s32 delta;
  s32 distance;
  s32 value;
  distance = *object2;
  delta = -1;
  if (0 < distance)
  {
    delta = 0;
    word = distance;
    value = distance;
    do
    {
      offset = word >> 1;
      if (!((fvalue) < (gt_fpu_from_bits(object2[(offset * 2) + 1]))))
      {
        delta = offset + 1;
        offset = value;
      }
      word = offset + delta;
      value = offset;
    }
    while (delta < offset);
    delta = delta + (-1);
  }
  if ((distance + (-1)) <= delta)
  {
    delta = distance + (-2);
  }
  return GenAddF(gt_fpu_from_bits(object2[(delta * 2) + 2]), GenDivF(GenMulF(GenSubF(gt_fpu_from_bits(object2[(delta * 2) + 4]), gt_fpu_from_bits(object2[(delta * 2) + 2])), GenSubF(fvalue, gt_fpu_from_bits(object2[(delta * 2) + 1]))), GenSubF(gt_fpu_from_bits(object2[(delta * 2) + 3]), gt_fpu_from_bits(object2[(delta * 2) + 1]))));
}
