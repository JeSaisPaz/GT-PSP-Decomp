/* GT PSP EBOOT 0x000ad350 - adapted operation */
#include "r2_call_ops.h"

void *r2_call_000ad350_op(u32 arg, u32 arg_b, u32 arg_c)
{
  void *ref;
  (void) arg;
  ref = r2_fn_a_0035e344(8);
  r2_fn_000af834(ref, arg_b, arg_c);
  return ref;
}
