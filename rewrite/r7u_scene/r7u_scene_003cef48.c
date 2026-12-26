/* GT PSP EBOOT 0x003cef48 - leaf helper */
#include "r7u_scene.h"

void *r7u_scene_003cef48(R7uObj_003cef48_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004c14c8);
  return r7u_callee_002ee0e8(object);
}
