/* GT PSP EBOOT 0x0012e05c - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012e05c(Arg0Object_67c590 *value, u32 value2)
{
  u32 *aux_ptr;
  s32 state;
  aux_ptr = GT_LOAD_P(void, value->voidptr_18);
  if (aux_ptr == 0)
  {
    state = FUN_0012dff0(value, value2, value->u32_8, value->u32_c);
    if (state == 0)
    {
      return 0xffffffff;
    }
    aux_ptr = GT_LOAD_P(void, value->voidptr_18);
  }
  return *aux_ptr;
}
