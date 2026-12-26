/* GT PSP EBOOT 0x0025770c - leaf helper */
#include "r4u_st.h"

void r4u_st_0025770c(R4uObj_0025770c_object *object, void *value2, u32 value3)
{
  R4uFrame_0025770c frame;
  r4u_callee_00265b3c(frame.f_20, r4u_str_004abb60);
  r4u_callee2_0024e660(object, frame.f_20);
  r4u_callee_00265d68(frame.f_20);
  GT_STORE_P(object->f_0 , r4u_tbl_004b4400);
  r4u_callee3_00257a78(((void *) object) + 0x38, value2);
  object->f_3c = value3;
  object->f_40 = 0;
  return;
}
