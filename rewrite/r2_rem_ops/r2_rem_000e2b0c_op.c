/* GT PSP EBOOT 0x000e2b0c - mark active entry once under lock */
#include "r2_rem_ops.h"

void r2_rem_000e2b0c_op(GenSelf_000e2b0c *value)
{
  GenObj_000e2b0c *object = GT_LOAD_P(GenObj_000e2b0c, value->f_0);
  GenEntry_000e2b0c *entry;

  if (object->f_52d != 0)
    return;
  gen_callee_a875ed_003304e0(&object->f_ec);
  entry = GT_LOAD_FN(GenVfn_000e2b0c_1, GT_LOAD_P(GenVt_000e2b0c, object->f_0)->f_50)(object, 0xffffffffu);
  if (entry != 0)
  {
    entry->f_6 = 1;
    object = GT_LOAD_P(GenObj_000e2b0c, value->f_0);
    object->f_52d = 1;
  }
  object = GT_LOAD_P(GenObj_000e2b0c, value->f_0);
  gen_callee_bdf83c_0033057c(&object->f_ec);
  return;
}
