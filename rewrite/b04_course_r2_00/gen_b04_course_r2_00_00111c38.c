/* GT PSP EBOOT 0x00111c38 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00111c38(u32 value, u32 value2, u32 *object3, u32 *object4)
{
  LocalView_b04_course_r2_00_00111c38_tmp *object_ptr;
  (void) value;
  (void) value2;
  object_ptr = FUN_00151300(value, value2);
  if (((1 << (object_ptr->u8_e9 & 0x1f)) & 0x200c02U) == 0)
  {
    *object3 = 0;
    *object4 = 0x3f800000;
    return;
  }
  FUN_b23f_00137cdc(object_ptr, object3, object4);
  return;
}
