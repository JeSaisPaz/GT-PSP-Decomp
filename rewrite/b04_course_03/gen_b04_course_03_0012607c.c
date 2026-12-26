/* GT PSP EBOOT 0x0012607c - leaf helper */
#include "b04_course_03.h"
u8 *gen_b04_course_03_0012607c(void *object1)
{
  u8 *aux_ptr;
  aux_ptr = FUN_00125fd8(object1);
  if (aux_ptr == 0)
  {
    aux_ptr = gen_arru8_004ee90c;
  }
  return aux_ptr;
}
