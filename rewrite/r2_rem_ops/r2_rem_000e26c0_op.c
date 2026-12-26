/* GT PSP EBOOT 0x000e26c0 - lock, mark entry, unlock, return not-enabled */
#include "r2_rem_ops.h"

u32 r2_rem_000e26c0_op(GenSelf_000e26c0 *value)
{
  GenObj_000e26c0 *object = GT_LOAD_P(GenObj_000e26c0, value->f_0);
  GenEntry_000e26c0 *entry;

  gen_callee_a875ed_003304e0(&object->f_ec);
  entry = GT_LOAD_FN(GenVfn_000e26c0_1, GT_LOAD_P(GenVt_000e26c0, object->f_0)->f_50)(object, 0xffffffffu);
  if (entry != 0)
    entry->f_7 = 1;
  gen_callee_bdf83c_0033057c(&object->f_ec);
  return (u8) ((u8)((r2_ext_000e111c(value) ^ 1u) & 0xffu));
}
