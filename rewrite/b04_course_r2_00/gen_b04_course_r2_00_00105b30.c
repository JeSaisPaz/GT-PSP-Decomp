/* GT PSP EBOOT 0x00105b30 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00105b30(u32 value, u32 *object2)
{
  void *aux_ptr;
  aux_ptr = FUN_002ee6f0(*object2);
  FUN_00105af0(value, aux_ptr);
  return;
}
