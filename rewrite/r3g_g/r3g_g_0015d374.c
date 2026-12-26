/* GT PSP EBOOT 0x0015d374 - leaf helper */
#include "r3g_g.h"

void r3g_g_0015d374(R4uObj_0015d374_object *object, s32 value2)
{
  s32 tmp;
  R4uObj_0015d374_ptr *ptr;
  ptr = (R4uObj_0015d374_ptr *) GT_LOAD_P(void, object->f_0);
  if (((void *) ptr) == ((void *) object))
  {
    return;
  }
  tmp = ptr->f_8;
  while (1)
  {
    if (value2 == tmp)
    {
      r3g_callee_003dbfd0(object, ptr);
      return;
    }
    ptr = (R4uObj_0015d374_ptr *) GT_LOAD_P(void, ptr->f_0);
    if (((void *) ptr) == ((void *) object))
      break;
    tmp = ptr->f_8;
  }

  return;
}
