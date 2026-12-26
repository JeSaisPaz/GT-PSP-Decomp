/* GT PSP EBOOT 0x0034c3ac - leaf helper */
#include "p2r5_b13_00.h"
#include "../include/gt_fpu.h"
float p2r5_p2r5_b13_00_0034c3ac(void *value, s32 value2, s32 value3)
{
  return gt_fpu_from_bits(*((u32 *) ((((GenSrem(value3 + 1, 2) * 2) + GenSrem(value2 + 1, 2)) * 4) + value)));
}
