/* GT PSP EBOOT 0x000b2698 - adapted operation */
#include "r2_leaf_ptr.h"

s32 r2_leafp_000b2698_op(s32 arg, GenObj_mech_lp_arg1_5f0cc0 *ctx_b)
{
  u16 selector;
  s32 slot;
  selector = ctx_b->f_0;
  if ((selector & 0xff) == 0xff)
  {
    if (selector == 0x1ff)
    {
      slot = arg + 0x90;
    }
    else
    {
      slot = arg + 0x88;
    }
  }
  else
  {
    slot = ((arg + 0xa4) + ((((u32)( (selector & 0xff)))) * 0x48)) + ((((u32)( ctx_b->f_1))) * 8);
  }
  return slot;
}
