/* GT PSP EBOOT 0x00123eac - adapted operation */
#include "r2_call_ops.h"

u32 r2_call_00123eac_get_undefined4_0x1fb0(GenObj_mech_co_arg0_f46eab *arg, u32 arg_b)
{
  GenObj_mech_co_00123eac_tmp *item;
  item = r2_fn_000db13c(arg_b, arg->f_1fb0);
  return (u8) (item->f_54 != 0);
}
