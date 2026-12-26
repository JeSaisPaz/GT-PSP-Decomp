/* GT PSP EBOOT 0x000f5c80 - adapted operation */
#include "r2_leaf_holder.h"

s32 r2_leafh_000f5c80_op(GenObj_mech_lh_arg0_20e3a4 *ctx, s32 arg_b)
{
  s16 status;
  s16 *ref;
  GenObj_mech_lh_000f5c80_ptr2 *item;
  s16 *ref_b;
  s16 *ref_c;
  ref_c = GT_LOAD_P(void, GT_LOAD_P(GenObj_mech_lh_000f5c80_ptr2, ctx->f_0)->f_8_ptr1);
  item = GT_LOAD_P(void, GT_LOAD_P(GenObj_mech_lh_000f5c80_ptr2, ctx->f_0)->f_4_ptr1);
  if ((((void *)( item))) == ref_c)
  {
    return -1;
  }
  status = item->f_0;
  ref_b = (((void *)( item))) + 4;
  ref = ref_b;
  while (1)
  {
    if (arg_b == status)
    {
      return (((s32)( ((((u32)( (((u16)( item->f_2)))))) << 0x11)))) >> 0x11;
    }
    if (ref_c == ref)
      break;
    status = *ref_b;
    ref_b = ref_b + 2;
    item = ((void *)( ref));
    ref = ref + 2;
  }

  return -1;
}
