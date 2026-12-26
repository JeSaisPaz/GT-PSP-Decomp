/* GT PSP EBOOT 0x00253fd4 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00253fd4(R4uObj_00253fd4_object *object)
{
  GT_STORE_P(object->f_0 , r4u_tbl_004b3730);
  r4u_callee_002579ec(((void *) object) + 0x18);
  r4u_callee_002579ec(((void *) object) + 0x14);
  return r4u_callee_002740b0(object);
}
