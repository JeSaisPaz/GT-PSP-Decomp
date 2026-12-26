/* GT PSP EBOOT 0x003a7efc - leaf helper */
#include "r7u_light.h"

void r7u_light_003a7efc(R7uObj_003a7efc_object *object)
{
  GT_STORE_P(object->f_0 , &r7u_ptr_004be020);
  r7u_callee_000938b4(((u32 *) object) + 8);
  GT_STORE_P(object->f_0 , &r7u_ptr_004bfe60);
  r7u_callee2_00360654(object);
  return;
}
