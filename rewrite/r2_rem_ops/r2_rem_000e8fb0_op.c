/* GT PSP EBOOT 0x000e8fb0 - release indexed slot under lock */
#include "r2_rem_ops.h"
void r2_rem_000e8fb0_op(GenObj_000e8fb0 *object, u32 index)
{
  GenSlot_000e8fb0 *slot = &object->slots[index];

  if (object->f_51c != slot->f_84)
    return;
  if (slot->f_88 != 0)
  {
    GT_LOAD_FN(GenVfn_000e8fb0_1, GT_LOAD_P(GenVt_000e8fb0, object->f_0)->f_78)(object, slot);
    return;
  }
  gen_callee_e8fb0_003304e0(&object->f_1c8, slot);
  if (slot->f_89 != 0)
  {
    if (GT_LOAD_FN(GenVfn_000e8fb0_2, object->f_1f8) != 0)
      GT_LOAD_FN(GenVfn_000e8fb0_2, object->f_1f8)(slot, object->f_1fc);
    slot->f_89 = 0;
  }
  gen_callee_bdf83c_0033057c(&object->f_1c8);
  return;
}
