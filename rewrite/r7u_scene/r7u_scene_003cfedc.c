/* GT PSP EBOOT 0x003cfedc - leaf helper */
#include "r7u_scene.h"

void *r7u_scene_003cfedc(R7uObj_003cfedc_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd730);
  return r7u_callee_002ee0e8(object);
}
