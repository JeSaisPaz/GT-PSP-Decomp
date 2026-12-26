/* GT PSP EBOOT 0x003a8b08 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a8b08(R7uObj_003a8b08_object *object, u32 value2)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be2d8);
  object->f_4 = value2;
  object->f_8 = 0;
  return;
}
