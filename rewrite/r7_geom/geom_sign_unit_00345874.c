/* GT PSP EBOOT 0x00345874 - nonzero magnitude maps to signed 1.0 */
#include "r7_geom.h"
#include "../include/gt_fpu.h"

float geom_sign_unit_00345874(float bits_f)
{
  u32 bits = gt_fpu_bits(bits_f);
  u32 result;
  result = 0;
  if ((bits & 0x7fffffff) != 0)
  {
    result = (bits & 0x80000000) | 0x3f800000;
  }
  return gt_fpu_from_bits(result);
}
