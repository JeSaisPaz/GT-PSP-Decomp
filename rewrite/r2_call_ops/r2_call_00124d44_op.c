/* GT PSP EBOOT 0x00124d44 - adapted operation */
#include "r2_call_ops.h"

float r2_call_00124d44_op(void *object1)
{
  GenObj_mech_co_00124d44_tmp *item;
  item = r2_fn_00123120(object1);
  return GenMulF(item->f_80, 0.017453292f);
}
