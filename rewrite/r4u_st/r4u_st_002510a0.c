/* GT PSP EBOOT 0x002510a0 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_002510a0(R4uObj_002510a0_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004b35b8);
  r4u_callee_00419728(((void *) object) + 0x38, object->f_40);
  GT_STORE_P(object->f_0 , r4u_tbl_004b3440);
  return r4u_callee_002794e4(object);
}
