/* GT PSP EBOOT 0x0011201c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0011201c(s32 *object, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  LocalView_b04_course_r2_00_0011201c_ptr *object_ptr;
  s32 offset;
  if (0 < (*object))
  {
    offset = 0;
    object_ptr = (void *) object;
    do
    {
      FUN_00111e94(object_ptr->s32_4, value2, value3);
      offset = offset + 1;
      object_ptr = (void *) (&object_ptr->s32_4);
    }
    while (offset < (*object));
  }
  return;
}
