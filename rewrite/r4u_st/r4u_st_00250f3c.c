/* GT PSP EBOOT 0x00250f3c - leaf helper */
#include "r4u_st.h"

void r4u_st_00250f3c(R4uObj_00250f3c_object *object, u32 value2, u32 value3)
{
  (void) value2;
  r4u_callee_0024e660(object, gt_ptr_from_u32(value2));
  GT_STORE_P(object->f_0 , r4u_tbl_004b35b8);
  GT_STORE_P(object->f_48 , &object->f_3c);
  object->f_4c = 0;
  object->f_3c = 0;
  object->f_40 = 0;
  GT_STORE_P(object->f_44 , &object->f_3c);
  object->f_50 = value3;
  object->f_54 = 0xffffffff;
  object->f_58 = 0;
  return;
}
