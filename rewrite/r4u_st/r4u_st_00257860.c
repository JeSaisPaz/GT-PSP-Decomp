/* GT PSP EBOOT 0x00257860 - leaf helper */
#include "r4u_st.h"

void r4u_st_00257860(R4uObj_00257860_object *object)
{
  object->f_4 = 0;
  GT_STORE_P(object->f_0 , r4u_tbl_004ce318);
  object->f_8 = 0;
  return;
}
