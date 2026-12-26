/* GT PSP EBOOT 0x00254394 - leaf helper */
#include "r4u_st.h"

void r4u_st_00254394(R4uObj_00254394_object *object, R4uObj_00254394_object2 *object2)
{
  R4uFrame_00254394 frame;
  u32 result;
  void *handle;
  R4uObj_00254394_ptr *entry;
  r4u_callee_00272acc(object);
  GT_STORE_P(object->f_0 , r4u_tbl_004b3730);
  r4u_callee4_00257a78(((void *) object) + 0x14, object2);
  entry = GT_LOAD_P(R4uObj_00254394_ptr, object2->f_0);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  result = GT_LOAD_FN(R4uVfn_00254394_1, GT_LOAD_P(R4uVt_00254394_ptr, entry->f_0)->f_120)(entry);
  handle = r4u_callee_00257c20(0x18, 4);
  r4u_callee_00252018(handle, 0, result, 0, 0);
  GT_STORE_P(frame.f_30[0] , handle);
  r4u_callee_00257ab8(((void *) object) + 0x18, frame.f_30);
  object->f_1c = 0;
  return;
}
