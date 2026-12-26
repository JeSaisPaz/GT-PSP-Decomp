/* GT PSP EBOOT 0x003ceb90 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003ceb90(R7uObj_003ceb90_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004c0338);
  GT_STORE_P(object->f_8 , &r7u_ptr_004c0320);
  GT_STORE_P(object->f_4 , &r7u_ptr_004d3118);
  return;
}
