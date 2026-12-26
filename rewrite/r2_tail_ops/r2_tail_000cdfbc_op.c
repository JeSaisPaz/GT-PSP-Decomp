/* GT PSP EBOOT 0x000cdfbc - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000cdfbc_op(GenObj_t07_arg0_1db263 *arg, u32 arg_b, u32 arg_c_word)
{
  u8 arg_c = (u8) arg_c_word;
  u32 *ref;
  ref = (((void *)( ((((void *)( arg))) + (((((s32)( arg_b))) >> 5) * 4))))) + 8;
  if (arg_c == '\0')
  {
    *ref = (*ref) & (~(1 << (arg_b & 0x1f)));
  }
  else
    if (((-1) < (((s32)( arg_b)))) && ((((s32)( arg_b))) < 4))
  {
    *ref = (*ref) | (1 << (arg_b & 0x1f));
    return;
  }
  return;
}
