/* GT PSP EBOOT 0x00257930 - leaf helper */
#include "r4u_rest.h"

u32 r4u_rest_00257930(R4uObj_00257930_object *object)
{
  s32 offset;
  offset = object->f_8;
  object->f_8 = offset + (-1);
  if ((offset == 1) && (object != 0))
  {
    return GT_LOAD_FN(R4uVfn_00257930_1, GT_LOAD_P(R4uVt_00257930_object, object->f_0)->f_4)(object);
  }
  return 1;
}
