/* GT PSP EBOOT 0x003a818c - leaf helper */
#include "r7u_light.h"

u32 r7u_light_003a818c(R7uObj_003a818c_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be260);
  return r7u_callee_002f46dc(object);
}
