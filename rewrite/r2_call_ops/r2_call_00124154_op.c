/* GT PSP EBOOT 0x00124154 - adapted operation */
#include "r2_call_ops.h"

float r2_call_00124154_op(void *object1)
{
  GenObj_mech_co_00124154_tmp *item;
  item = r2_fn_001237b4(object1);
  return item->f_98;
}
