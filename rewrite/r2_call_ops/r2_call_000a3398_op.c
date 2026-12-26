/* GT PSP EBOOT 0x000a3398 - adapted operation */
#include "r2_call_ops.h"

void *r2_call_000a3398_op(u32 arg)
{
  void *ref;
  ref = r2_fn_a_0035e344(0x4d8);
  r2_fn_000a3310(ref);
  r2_fn_000a1450(ref, arg);
  return ref;
}
