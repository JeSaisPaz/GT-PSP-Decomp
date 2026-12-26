/* GT PSP EBOOT 0x003ceadc - leaf helper */
#include "r7u_scene.h"

u32 r7u_scene_003ceadc(R7uObj_003ceadc_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004c0338);
  GT_STORE_P(object->f_8 , &r7u_ptr_004c0320);
  GT_STORE_P(object->f_4 , &r7u_ptr_004d3118);
  return r7u_callee_00360654(gt_u32_from_ptr(object));
}
