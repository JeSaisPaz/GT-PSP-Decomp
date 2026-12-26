/* GT PSP EBOOT 0x003a1f5c - leaf helper */
#include "r7u_light.h"

u32 r7u_light_003a1f5c(R7uObj_003a1f5c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bd798);
  return r7u_callee_002f46dc(object);
}
