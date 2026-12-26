/* GT PSP EBOOT 0x00152740 - leaf helper */
#include "b05_ui_r2_00.h"
#include "../include/gt_fpu.h"
float gen_b05_ui_r2_00_00152740(Arg0Object_402260 *value, s32 value2)
{
  return gt_fpu_from_bits(*((u32 *) ((((u8 *) GT_LOAD_P(void, value->voidptr_c)) + ((value2 >> 1) * 4)) + 0x330)));
}
