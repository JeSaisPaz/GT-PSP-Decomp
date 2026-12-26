/* GT PSP EBOOT 0x000e2864 - mark indexed entry flag under lock */
#include "r2_rem_ops.h"

void r2_rem_000e2864_op(GenSelf_000e2864 *value, s32 index)
{
  GenObj_000e2864 *object = GT_LOAD_P(GenObj_000e2864, value->f_0);
  GenEntry_000e2864 *entry;

  if (object->f_4b4[index] != 0)
    return;
  gen_callee_a875ed_003304e0(&object->f_ec);
  entry = GT_LOAD_FN(GenVfn_000e2864_1, GT_LOAD_P(GenVt_000e2864, object->f_0)->f_50)(object, 0xffffffffu);
  if (entry != 0)
  {
    entry->bytes[index] = 1;
    object = GT_LOAD_P(GenObj_000e2864, value->f_0);
    object->f_4b4[index] = 1;
  }
  object = GT_LOAD_P(GenObj_000e2864, value->f_0);
  gen_callee_bdf83c_0033057c(&object->f_ec);
  return;
}
