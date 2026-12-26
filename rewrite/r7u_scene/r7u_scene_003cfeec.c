/* GT PSP EBOOT 0x003cfeec - leaf helper */
#include "r7u_scene.h"

void *r7u_scene_003cfeec(R7uObj_003cfeec_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd730);
  return r7u_callee_002ee0e8(object);
}
