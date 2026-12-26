/* GT PSP EBOOT 0x00123550 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00123550(Arg0Object_f7a98d *value, u32 value2, u32 value3)
{
  if (value->u8_1fcf == '\0')
  {
    value->u32_1fb8 = value2;
    FUN_00123148(value, value2);
    GT_LOAD_FN(Vcall_00123550_1, GT_LOAD_P(Vtable_00123550_obj1, ((LocalView_b04_course_03_00123550_obj1 *) GT_LOAD_P(void, value->voidptr_1fa4))->ptr_0)->ptr_18)(GT_LOAD_P(void, value->voidptr_1fa4), value3);
    value->u8_1fc5 = 1;
  }
  return;
}
