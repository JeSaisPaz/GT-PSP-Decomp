/* GT PSP EBOOT 0x00254054 - leaf helper */
#include "r4u_st.h"

void r4u_st_00254054(R4uObj_00254054_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004b3730);
  r4u_callee_002579ec(((void *) object) + 0x18);
  r4u_callee_002579ec(((void *) object) + 0x14);
  r4u_callee_002740b0(object);
  r4u_callee_00331254(object, 0x20, 4);
  return;
}
