/* GT PSP EBOOT 0x000db160 - adapted operation */
#include "r2_call_ops.h"

u32 r2_call_000db160_op(void *object1, u32 value2)
{
  GenObj_mech_co_000db160_tmp *item;
  item = r2_fn_a_000db13c(object1, value2);
  return item->f_78;
}
