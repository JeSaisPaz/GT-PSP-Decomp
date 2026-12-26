/* GT PSP EBOOT 0x003cb8e0 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003cb8e0(R7uObj_003cb8e0_object *object)
{
  R7uCode ptr;
  s32 tmp;
  GT_STORE_P(object->f_0 , &r7u_ptr_004c13f8);
  tmp = ((s32) object->f_10) >> 1;
  if ((object->f_10 & 1) == 0)
  {
    ptr = (R7uCode ) GT_LOAD_P(void, object->f_c);
  }
  else
  {
    ptr = GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) ((*((s32 *) (GT_LOAD_P(void, object->f_8) + tmp))) + GT_LOAD_P(void, object->f_c))));
  }
  ((R7uFn_void_vp) ptr)(GT_LOAD_P(void, object->f_8) + tmp, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0.0f, 0.0f);
  GT_STORE_P(object->f_0 , &r7u_ptr_004c12e0);
  r7u_callee2_00360654(object);
  return;
}
