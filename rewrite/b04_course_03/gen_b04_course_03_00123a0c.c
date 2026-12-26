/* GT PSP EBOOT 0x00123a0c - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00123a0c(Arg0Object_42fa0c *value, void *value2)
{
  LocalView_b04_course_03_00123a0c_ptr *object_ptr;
  void *aux_ptr;
  object_ptr = FUN_00123120(value);
  aux_ptr = (void *) GT_LOAD_FN(Vcall_00123a0c_1, GT_LOAD_P(Vtable_00123a0c_ptr, object_ptr->ptr_0)->ptr_24)(object_ptr);
  FUN_0034a734(value2, aux_ptr);
  if (value->u8_2107 == '\0')
  {
    return;
  }
  FUN_0034b47c(1.5707963705062866f, value2);
  return;
}
