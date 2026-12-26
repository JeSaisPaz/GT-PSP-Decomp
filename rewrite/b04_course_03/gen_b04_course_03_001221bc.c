/* GT PSP EBOOT 0x001221bc - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_001221bc(u32 value, u32 value2, s32 value3)
{
  s32 state;
  LocalView_b04_course_03_001221bc_ptr *object_ptr;
  s32 status;
  (void) value;
  if ((((value3 < 0) || ((state = FUN_000d890c(value2, value3), state != 1))) || ((object_ptr = FUN_9ec7_000d8d90(value2, value3), object_ptr == 0))) || ((status = GT_LOAD_FN(Vcall_001221bc_1, GT_LOAD_P(Vtable_001221bc_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr), status == 0)))
  {
    return 0;
  }
  return 1;
}
