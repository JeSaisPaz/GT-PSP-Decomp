/* GT PSP EBOOT 0x001233f0 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001233f0(Arg0Object_f77a35 *value)
{
  void *aux_ptr;
  s32 offset;
  offset = 0;
  aux_ptr = GT_LOAD_P(void, value->voidptr_1f70);
  while (1)
  {
    offset = offset + 1;
    FUN_001220d8(aux_ptr);
    if (offset == 0xd)
      break;
    aux_ptr = GT_LOAD_P(void, value->voidptr_1f74);
    value = ((void *) value) + 4;
  }

  return;
}
