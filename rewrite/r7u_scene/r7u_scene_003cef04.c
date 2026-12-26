/* GT PSP EBOOT 0x003cef04 - leaf helper */
#include "r7u_scene.h"

void *r7u_scene_003cef04(R7uObj_003cef04_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004c1500);
  return r7u_callee_002ee0e8(object);
}
