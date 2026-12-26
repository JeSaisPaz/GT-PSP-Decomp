/* GT PSP EBOOT 0x000ccf98 - adapted operation */
#include "r2_leaf_ptr.h"

u64 r2_leafp_000ccf98_op(float fvalue, GenObj_mech_lp_arg1_c20c3c *ctx_b, GenObj_mech_lp_arg2_92df55 *ctx_c)
{
  GenFrame_000ccf98 frame;
  s32 index;
  index = ctx_c->f_0 - ctx_b->f_0;
  frame.f_c = GenSubF((float) ctx_c->f_4, (float) ctx_b->f_4);
  if (index < 1)
  {
    if ((index < 0) && (0.0f < frame.f_c))
    {
      frame.f_c = GenSubF(frame.f_c, fvalue);
      index = index + 1;
    }
  }
  else
    if (frame.f_c < 0.0f)
  {
    frame.f_c = GenAddF(frame.f_c, fvalue);
    index = index - 1;
  }
  return r2_concat44(r2_f32_bits(frame.f_c), ((u32)( index)));
}
