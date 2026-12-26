/* GT PSP EBOOT 0x00124174 - adapted operation */
#include "r2_call_ops.h"

float r2_call_00124174_op(void *object1)
{
  GenObj_mech_co_00124174_tmp *item;
  item = r2_fn_001237b4(object1);
  return item->f_9c;
}
