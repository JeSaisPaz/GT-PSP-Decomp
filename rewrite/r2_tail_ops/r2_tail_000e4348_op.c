/* GT PSP EBOOT 0x000e4348 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000e4348_op(GenObj_t06_arg0_c0a2be *arg)
{
  GenObj_t06_000e4348_tmp *item;
  u8 slot;
  slot = 1;
  if (((arg->f_1c != 0) && ((slot = 0, arg->f_2e4 != 0))) && (arg->f_24 != 0))
  {
    item = r2_fn_000e3ea0(arg);
    slot = item->f_5 != '\0';
  }
  return (u8) (slot);
}
