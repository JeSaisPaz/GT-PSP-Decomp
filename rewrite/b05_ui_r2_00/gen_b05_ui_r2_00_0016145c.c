/* GT PSP EBOOT 0x0016145c - leaf helper */
#include "b05_ui_r2_00.h"
s32 gen_b05_ui_r2_00_0016145c(Arg0Object_44ad15 *object, u32 value2)
{
  s32 state;
  s32 status;
  status = 0;
  state = GT_LOAD_FN(Vcall_0016145c_1, GT_LOAD_P(Vtable_0016145c_object, object->ptr_0)->ptr_118)(object, gt_ptr_from_u32(value2));
  while ((state != 0) && ((status = GT_LOAD_FN(Vcall_0016145c_2, GT_LOAD_P(Vtable_0016145c_object, object->ptr_0)->ptr_11c)(object, value2, state), status == 0)))
  {
    state = FUN_00161ce0(state);
  }

  return status;
}
