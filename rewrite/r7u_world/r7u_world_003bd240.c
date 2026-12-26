/* GT PSP EBOOT 0x003bd240 - leaf helper */
#include "r7u_world.h"

void r7u_world_003bd240(u32 value, R7uObj_003bd240_object2 *object2, R7uObj_003bd240_object3 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) fvalue10;
  (void) fvalue7;
  (void) fvalue8;
  (void) fvalue9;
  (void) value4;
  (void) value5;
  (void) value6;
  R7uObj_003bd240_ptr *ptr;
  u8 *tmp;
  (void) value;
  object3 = (R7uObj_003bd240_object3 *) GT_LOAD_P(void, object3->f_0);
  tmp = 0;
  if (object3 != 0)
  {
    tmp = ((R7uFn_vp_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, object3->f_0) + 0xc)))))(object3);
  }
  ptr = (R7uObj_003bd240_ptr *) GT_LOAD_P(void, object2->f_0);
  GT_STORE_P(object2->f_0 , tmp);
  if (ptr == 0)
  {
    return;
  }
  ((R7uFn_void_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, ptr->f_0) + 4)))))(ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
  return;
}
