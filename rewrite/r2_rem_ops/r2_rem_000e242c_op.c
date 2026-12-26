/* GT PSP EBOOT 0x000e242c - lock entry and store two timing fields */
#include "r2_rem_ops.h"

u32 r2_rem_000e242c_op(GenSelf_000e242c *value, u32 unused, u32 value2, u32 value3)
{
  GenObj_000e242c *object = GT_LOAD_P(GenObj_000e242c, value->f_0);
  GenEntry_000e242c *entry;

  (void)unused;
  gen_callee_a875ed_003304e0(&object->f_ec);
  entry = GT_LOAD_FN(GenVfn_000e242c_1, GT_LOAD_P(GenVt_000e242c, object->f_0)->f_50)(object, 0xffffffffu);
  if (entry != 0)
  {
    entry->f_30 = value2;
    entry->f_34 = value3;
  }
  object = GT_LOAD_P(GenObj_000e242c, value->f_0);
  return gen_callee_bdf83c_0033057c(&object->f_ec);
}
