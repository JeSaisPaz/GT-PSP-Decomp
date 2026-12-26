/* GT PSP EBOOT 0x000f99d0 - adapted operation */
#include "r2_call_ops.h"

u8 r2_call_000f99d0_op(void *object1)
{
  GenObj_mech_co_000f99d0_tmp *item;
  item = r2_fn_a_000f99ac(object1);
  return item->f_10;
}
