/* GT PSP EBOOT 0x0017eba4 - leaf helper */
#include "p2r2_b05_00.h"
void *gen_p2r2_b05_00_0017eba4(Arg0Object_7405f4 *value, u32 value2)
{
  if (value->s32_1ec == 0)
  {
    return FUN_0017e3f8(gt_fpu_from_bits(0x3e4ccccd), gt_fpu_from_bits(0x3f800000), gt_fpu_from_bits(0x43000000), value, value2);
  }
  return FUN_0017e3f8(gt_fpu_from_bits(0), gt_fpu_from_bits(0x3f800000), gt_fpu_from_bits(0x461c4000), value, value2);
}
