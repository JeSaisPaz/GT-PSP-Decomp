/* GT PSP EBOOT 0x0012e0a4 - adapted operation */
#include "r2_call_ops.h"

u64 r2_call_0012e0a4_get_int_0x18(GenObj_mech_co_arg0_6eb385 *arg, s32 arg_b)
{
  GenObj_mech_co_0012e0a4_tmp *item;
  u32 slot;
  u32 slot_b;
  s32 status;
  status = r2_fn_0012e05c(arg, arg_b);
  slot = 0xffffffff;
  slot_b = 0xffffffff;
  if (arg_b < status)
  {
    item = (GenObj_mech_co_0012e0a4_tmp *)(void *)(((u8 *) GT_LOAD_P(void, arg->f_18_ptr)) + (arg_b * 0x10));
    slot = item->f_10;
    slot_b = item->f_14;
  }
  return ((((u64)( slot_b))) << 32) | (((u32)( slot)));
}
