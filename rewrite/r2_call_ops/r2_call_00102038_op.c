/* GT PSP EBOOT 0x00102038 - adapted operation */
#include "r2_call_ops.h"

void r2_call_00102038_op(float fvalue, u32 arg_b)
{
  r2_fn_00101fd8(arg_b, 1);
  r2_fn_00101eb4(arg_b, 1, 100.0f);
  r2_fn_00101f54(arg_b, 1);
  r2_fn_00101eb4(arg_b, 1, GenNegF(fvalue));
  r2_fn_00101f54(arg_b, 1);
  return;
}
