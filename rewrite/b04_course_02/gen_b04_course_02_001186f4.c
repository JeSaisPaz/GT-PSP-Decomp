/* GT PSP EBOOT 0x001186f4 - leaf helper */
#include "b04_course_02.h"
u8 *gen_b04_course_02_001186f4(Arg0Object_202f6d *value)
{
  s32 state;
  u8 *aux_ptr;
  state = FUN_001233b4(value->u32_1e0);
  aux_ptr = (u8 *) 0x1;
  if (state == 0)
  {
    aux_ptr = (u8 *) GT_LOAD_P(void, gen_ptr_0048687c);
  }
  return aux_ptr;
}
