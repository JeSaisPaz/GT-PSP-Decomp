/* GT PSP EBOOT 0x001288dc - leaf helper */
#include "b04_course_03.h"
s32 gen_b04_course_03_001288dc(void *value)
{
  s32 state;
  u8 *aux_ptr;
  GT_PTR32(u8) *temp_ptr;
  s32 offset;
  offset = 0;
  temp_ptr = gen_tbl_00486b10;
  aux_ptr = (u8 *) GT_LOAD_P(void, gen_ptr_00486b10);
  while (1)
  {
    temp_ptr = (GT_PTR32(u8) *) (((u8 *) temp_ptr) + 8);
    state = FUN_00331fd8(aux_ptr, value);
    if (state == 0)
    {
      return offset;
    }
    offset = offset + 1;
    if (offset == 0x72)
      break;
    aux_ptr = GT_LOAD_P(u8, *temp_ptr);
  }

  return -1;
}
