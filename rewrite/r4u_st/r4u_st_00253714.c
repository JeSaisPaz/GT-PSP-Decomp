/* GT PSP EBOOT 0x00253714 - leaf helper */
#include "r4u_st.h"

void r4u_st_00253714(R4uObj_00253714_object *object, void *value2, void *value3, u32 value4)
{
  r4u_callee_00272acc(object);
  GT_STORE_P(object->f_0 , r4u_tbl_004b3730);
  r4u_callee3_00257a78(((void *) object) + 0x14, value2);
  r4u_callee3_00257a78(((void *) object) + 0x18, value3);
  object->f_1c = value4;
  return;
}
