/* GT PSP EBOOT 0x0011c9a8 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011c9a8(Arg0Object_2c6f91 *value)
{
  void *aux_ptr;
  LocalView_b04_course_02_0011c9a8_tmp2 *object_ptr;
  s32 offset;
  offset = 0;
  aux_ptr = GT_LOAD_P(void, value->voidptr_250);
  object_ptr = (void *) value;
  while (1)
  {
    offset = offset + 1;
    FUN_001222ec(aux_ptr);
    if (offset == 0xd)
      break;
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_254);
    object_ptr = ((void *) object_ptr) + 4;
  }

  value->u32_200 = 0;
  value->u32_204 = 0;
  value->u32_208 = 0;
  value->u32_20c = 0;
  value->u32_214 = 0;
  value->u32_210 = 0;
  value->f32_218 = GenBitsF32((u32) 0x42480000);
  value->u32_21c = 0;
  value->u8_24e = 0;
  return;
}
