/* GT PSP EBOOT 0x000f9c18 - adapted operation */
#include "r2_call_ops.h"

float r2_call_000f9c18_op(void *arg)
{
  s32 index;
  s32 status;
  float fvalue;
  index = r2_fn_000f9a60(arg);
  status = r2_fn_000f9a84(arg, index - 1);
  if (status == 0)
  {
    return 0;
  }
  fvalue = r2_fn_000f9b9c(arg, index - 1);
  return fvalue;
}
