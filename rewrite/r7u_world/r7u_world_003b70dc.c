/* GT PSP EBOOT 0x003b70dc - leaf helper */
#include "r7u_world.h"

void r7u_world_003b70dc(R7uObj_003b70dc_object *object, u32 value2, u32 value3, float fvalue4)
{
  (void) value2;
  R7uObj_003b70dc_ptr *ptr;
  GT_STORE_P(object->f_0 , &r7u_ptr_004bff38);
  ptr = (R7uObj_003b70dc_ptr *) GT_LOAD_P(void, object->f_c);
  if (ptr != 0)
  {
    ((R7uFn_void_vp_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) GT_LOAD_P(void, ptr->f_0)))))(ptr, GT_LOAD_P(void, object->f_8), gt_ptr_from_u32(value3), fvalue4);
    GT_STORE_P(object->f_8 , 0);
    GT_STORE_P(object->f_c , 0);
  }
  GT_STORE_P(object->f_0 , &r7u_ptr_004bb518);
  return;
}
