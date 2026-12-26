/* GT PSP EBOOT 0x003a8104 - leaf helper */
#include "r7u_light.h"

u32 r7u_light_003a8104(R7uObj_003a8104_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be288);
  return r7u_callee_002f46dc(object);
}
