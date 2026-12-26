/* GT PSP EBOOT 0x00398038 - leaf helper */
#include "r7u_light.h"

void r7u_light_00398038(R7uObj_00398038_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004bbf08);
  r7u_callee_000788e8(((u32 *) object) + 1);
  GT_STORE_P(object->f_0 , &r7u_ptr_004d3118);
  return;
}
