/* GT PSP EBOOT 0x000e18dc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000e18dc_op(GenObj_rem_arg0_01fb7c *object)
{
  void *handle;
  s32 state;
  GenObj_rem_000e18dc_ptr *entry;
  s32 offset;
  offset = 2;
  handle = gen_callee_bdb3e6_0030579c();
  gen_callee_8fe5c9_00305908(handle);
  entry = GT_LOAD_P(GenObj_rem_000e18dc_ptr, object->f_0);
  do
  {
    if (entry != 0)
    {
      if ((entry->f_521 != '\0') || ((state = GT_LOAD_FN(GenVfn_000e18dc_1, GT_LOAD_P(GenVt_000e18dc_ptr, entry->f_0)->f_8)(entry), state == 0)))
      {
        gen_callee_34f713_000e17cc(object);
        return 0;
      }
      gen_callee_99aab1_000e9560(entry);
      gen_callee_ba592e_000e96f4(entry, 0);
      entry->f_521_u8 = 1;
      entry->f_50c = 1;
    }
    offset = offset + (-1);
    entry = GT_LOAD_P(GenObj_rem_000e18dc_ptr, object->f_4);
    if (offset == 0)
    {
      return 1;
    }
  }
  while (1);
}
