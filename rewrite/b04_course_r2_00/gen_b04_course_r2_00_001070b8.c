/* GT PSP EBOOT 0x001070b8 - leaf helper */
#include "b04_course_r2_00.h"
u32 gen_b04_course_r2_00_001070b8(Arg0Object_9eba0d *object, u32 value2)
{
  u32 result;
  u32 *aux_ptr;
  aux_ptr = GT_LOAD_P(void, object->voidptr_0);
  result = FUN_0010706c(value2);
  return (u8) (((*aux_ptr) & (1 << (result & 0x1f))) != 0);
}
