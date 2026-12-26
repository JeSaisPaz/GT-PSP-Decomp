/* GT PSP EBOOT 0x0024c400 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024c400(R4uObj_0024c400_object *object)
{
  R4uFrame_0024c400 frame;
  u8 *handle;
  GT_PTR32(u8) *handle2;
  GT_PTR32(u32) *handle3;
  u32 result;
  void *handle4;
  u32 *handle5;
  u32 *handle6;
  u32 *handle7;
  R4uObj_0024c400_ptr7 *entry;
  R4uObj_0024c400_ptr8 *entry2;
  handle2 = r4u_arru8ptr_004db72c;
  handle3 = (void *) frame.f_6c;
  do
  {
    entry2 = (void *) handle3;
    entry = (void *) handle2;
    handle5 = GT_LOAD_P(void, entry->f_4);
    handle6 = GT_LOAD_P(void, entry->f_8);
    handle7 = GT_LOAD_P(void, entry->f_c);
    GT_STORE_P(entry2->f_0 , GT_LOAD_P(void, entry->f_0));
    GT_STORE_P(entry2->f_4 , handle5);
    GT_STORE_P(entry2->f_8 , handle6);
    GT_STORE_P(entry2->f_c , handle7);
    handle = GT_LOAD_P(void, r4u_ptr_004db74c);
    handle2 = ((void *) entry) + 0x10;
    handle3 = (void *) (&entry2->f_10);
  }
  while ((((void *) entry) + 0x10) != r4u_tbl_004db74c);
  handle5 = GT_LOAD_P(void, entry->f_14);
  GT_STORE_P(entry2->f_18 , GT_LOAD_P(void, entry->f_18));
  GT_STORE_P(entry2->f_10 , handle);
  GT_STORE_P(entry2->f_14 , handle5);
  handle2 = r4u_arru8ptr_004db700;
  handle3 = (void *) frame.f_40;
  do
  {
    entry2 = (void *) handle3;
    entry = (void *) handle2;
    handle5 = GT_LOAD_P(void, entry->f_4);
    handle6 = GT_LOAD_P(void, entry->f_8);
    handle7 = GT_LOAD_P(void, entry->f_c);
    GT_STORE_P(entry2->f_0 , GT_LOAD_P(void, entry->f_0));
    GT_STORE_P(entry2->f_4 , handle5);
    GT_STORE_P(entry2->f_8 , handle6);
    GT_STORE_P(entry2->f_c , handle7);
    handle2 = ((void *) entry) + 0x10;
    handle3 = (void *) (&entry2->f_10);
  }
  while ((((void *) entry) + 0x10) != r4u_tbl_004db720);
  handle5 = GT_LOAD_P(void, entry->f_18);
  handle6 = GT_LOAD_P(void, entry->f_14);
  GT_STORE_P(entry2->f_10 , GT_LOAD_P(void, r4u_ptr_004db720));
  GT_STORE_P(entry2->f_18 , handle5);
  GT_STORE_P(entry2->f_14 , handle6);
  GT_STORE_P(frame.f_6c[0] , object);
  GT_STORE_P(frame.f_40[0] , object);
  result = sceFontNewLib(frame.f_6c, &frame.f_70);
  object->f_0 = result;
  if (frame.f_70 == 0)
  {
    result = sceFontNewLib(frame.f_40, &frame.f_70);
    object->f_4 = result;
    if (frame.f_70 == 0)
    {
      r4u_callee_0024b4d8();
      handle4 = r4u_callee_0035e344(0x14);
      r4u_callee_0024bd08(handle4, r4u_str_004ab384);
      GT_STORE_P(object->f_8 , handle4);
      if ((handle4 != 0) && ((handle4 = r4u_callee_0024bb80(handle4, object->f_0, 0), handle4 != 0)))
      {
        r4u_callee_0024ba18(GT_LOAD_P(void, object->f_8), object->f_0, 0);
      }
      handle4 = r4u_callee_0035e344(0x60);
      r4u_callee_0024cec0(handle4);
      GT_STORE_P(object->f_c , handle4);
      if (handle4 != 0)
      {
        r4u_callee_0024d1e0(handle4, object->f_4);
      }
    }
  }
  return;
}
