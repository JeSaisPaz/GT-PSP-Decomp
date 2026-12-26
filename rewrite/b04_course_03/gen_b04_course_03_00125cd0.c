/* GT PSP EBOOT 0x00125cd0 - leaf helper */
#include "b04_course_03.h"
Arg3Object_156289 *gen_b04_course_03_00125cd0(Arg0Object_8bd7f8 *object, u32 value2, u32 value3, Arg3Object_156289 *value4)
{
  u32 result;
  u32 call_result;
  void *aux_ptr;
  FUN_00125980(value4);
  aux_ptr = GT_LOAD_P(void, object->voidptr_4);
  if (aux_ptr != 0)
  {
    result = FUN_0031d894(value3);
    call_result = FUN_0031d4d8(result, 0);
    value4->u32_20 = (call_result & 0x1ff) | value4->u32_20;
    aux_ptr = FUN_001261a0(aux_ptr, value2);
    if (aux_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00125cd0_1, GT_LOAD_P(Vtable_00125cd0_object, object->ptr_0)->ptr_c)(object, (void *) (((u8 *) aux_ptr) + 4), value3, value4);
    }
  }
  return value4;
}
