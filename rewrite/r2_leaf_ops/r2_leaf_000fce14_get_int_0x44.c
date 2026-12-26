/* GT PSP EBOOT 0x000fce14 - adapted operation */
#include "r2_leaf_ops.h"

float r2_leaf_000fce14_get_int_0x44(GenObj_mech_lo_arg0_df27a9 *arg, s32 arg_b, s32 arg_c)
{
  float fvalue;
  fvalue = GenBitsF32(((u32)( 0)));
  if (arg_c < arg->f_44)
  {
    u32 *arr = GT_LOAD_P(u32, *((GT_PTR32(u32) *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_48_ptr)) + (arg_c * 8) + 4)));
    fvalue = gt_fpu_from_bits(arr[arg_b]);
  }
  return fvalue;
}
