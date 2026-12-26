/* GT PSP EBOOT 0x003b7070 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b7070(R7uObj_003b7070_object *object, u32 value2, u32 value3)
{
  (void) value2;
  R7uObj_003b7070_ptr *ptr;
  GT_STORE_P(object->f_0 , &r7u_ptr_004bff08);
  ptr = (R7uObj_003b7070_ptr *) GT_LOAD_P(void, object->f_c);
  if (ptr != 0)
  {
    ((R7uFn_void_vp_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) GT_LOAD_P(void, ptr->f_0)))))(ptr, GT_LOAD_P(void, object->f_8), gt_ptr_from_u32(value3), 0.0f);
    GT_STORE_P(object->f_c , 0);
    GT_STORE_P(object->f_8 , 0);
  }
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb518);
  r7u_callee3_00360654(object);
  return;
}
