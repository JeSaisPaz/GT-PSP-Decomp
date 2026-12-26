/* GT PSP EBOOT 0x0024ca7c - leaf helper */
#include "r4u_props.h"

void r4u_props_0024ca7c(R4uObj_0024ca7c_object *object)
{
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  GT_STORE_P(object->f_24 , &object->f_18);
  object->f_28 = 0;
  object->f_18 = 0;
  object->f_1c = 0;
  GT_STORE_P(object->f_20 , &object->f_18);
  return;
}
