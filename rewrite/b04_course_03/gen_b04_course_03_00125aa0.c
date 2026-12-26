/* GT PSP EBOOT 0x00125aa0 - leaf helper */
#include "b04_course_03.h"
u32 *gen_b04_course_03_00125aa0(u32 value, s32 value2)
{
  u32 *aux_ptr;
  (void) value;
  aux_ptr = 0;
  if (value2 == 0)
  {
    aux_ptr = gen_arru32_004ee8dc;
  }
  return aux_ptr;
}
