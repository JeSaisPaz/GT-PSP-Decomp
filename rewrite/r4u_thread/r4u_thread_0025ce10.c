/* GT PSP EBOOT 0x0025ce10 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025ce10(R4uObj_0025ce10_object *object)
{
  r4u_callee_00272acc(object);
  GT_STORE_P(object->f_0 , r4u_tbl_004ce468);
  r4u_callee2_00257ab8(((void *) object) + 0x14, r4u_arrs32_004f2ed8);
  GT_STORE_P(object->f_18_ptr , &object->f_18);
  GT_STORE_P(object->f_1c , &object->f_18);
  return;
}
