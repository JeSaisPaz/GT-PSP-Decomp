/* GT PSP EBOOT 0x003a7f40 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a7f40(R7uObj_003a7f40_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be020);
  r7u_callee_000938b4(((u32 *) object) + 8);
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfe60);
  return;
}
