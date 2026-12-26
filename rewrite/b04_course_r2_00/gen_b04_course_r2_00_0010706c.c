/* GT PSP EBOOT 0x0010706c - leaf helper */
#include "b04_course_r2_00.h"
u32 gen_b04_course_r2_00_0010706c(u32 value)
{
  Frame_0010706c frame;
  LocalView_b04_course_r2_00_0010706c_ptr *object_ptr;
  u32 word;
  frame.slot_20[0] = value;
  object_ptr = FUN_003d6464(gen_tbl_004d97e8, gen_arru8_004d97f0, frame.slot_20);
  word = 0xffffffff;
  if (((void *) object_ptr) != gen_arru8_004d97f0)
  {
    word = object_ptr->u32_4;
  }
  return word;
}
