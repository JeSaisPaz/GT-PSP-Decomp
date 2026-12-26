/* GT PSP EBOOT 0x001222ec - leaf helper */
#include "b04_course_03.h"
void *gen_b04_course_03_001222ec(Arg0Object_239239 *object)
{
  if (object->s32_4 != 0)
  {
    gen_b04_course_03_001222ec(GT_LOAD_P(void, object->voidptr_4));
  }
  return GT_LOAD_FN(Vcall_001222ec_1, GT_LOAD_P(Vtable_001222ec_object, object->ptr_0)->ptr_c)(object);
}
