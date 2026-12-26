/* GT PSP EBOOT 0x001620a0 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_001620a0(Arg0Object_745623 *object, u32 value2)
{
  return GT_LOAD_FN(Vcall_001620a0_1, GT_LOAD_P(Vtable_001620a0_object, object->ptr_0)->ptr_20c)(object, gt_ptr_from_u32(value2));
}
