/* GT PSP EBOOT 0x003aa7c8 - leaf helper */
#include "r7u_world.h"

float r7u_world_003aa7c8(R7uObj_003aa7c8_object *object, R7uObj_003aa7c8_object2 *object2)
{
  R7uObj_003aa7c8_fval *fval;
  fval = (R7uObj_003aa7c8_fval *) GT_LOAD_P(void, object2->f_0);
  return (((object->f_0 * fval->f_0) + 0.0f) + (object->f_4 * fval->f_4)) + (object->f_8 * fval->f_8);
}
