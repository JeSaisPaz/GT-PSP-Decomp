/* GT PSP EBOOT 0x00254118 - leaf helper */
#include "r4u_st.h"

void fn_str_strecord_00254118(R4uObj_00254118_object *object)
{
  R4uFrame_00254118 frame;
  s32 state;
  R4uFp_00254118_ptr word;
  void *handle;
  word = GT_LOAD_FN(R4uFp_00254118_ptr, GT_LOAD_P(R4uVt_00254118_object, object->f_0)->f_108);
  r4u_callee_00381eb8(&frame.f_2c, r4u_str_004ab7ec, frame.f_2f);
  (*word)(object, &frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  handle = r4u_callee_00272a94();
  if (handle != 0)
  {
    r4u_callee_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    r4u_callee_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  r4u_callee_00383108(object, r4u_str_004ab810, (u32) (__UINTPTR_TYPE__) r4u_data_00253bd4);
  r4u_callee_00383108(object, r4u_str_004ab81c, (u32) (__UINTPTR_TYPE__) r4u_data_00253930);
  r4u_callee_00383108(object, r4u_str_004ab828, (u32) (__UINTPTR_TYPE__) r4u_data_00253cb0);
  r4u_callee_00383108(object, r4u_str_004ab834, (u32) (__UINTPTR_TYPE__) r4u_data_00253894);
  r4u_callee_003838e8(object, r4u_arru8_004ab840, (u32) (__UINTPTR_TYPE__) r4u_data_00253d74, (u32) (__UINTPTR_TYPE__) r4u_data_00253d74);
  r4u_callee_003838e8(object, r4u_str_004ab848, (u32) (__UINTPTR_TYPE__) r4u_data_00253d74, (u32) (__UINTPTR_TYPE__) r4u_data_00253d74);
  r4u_callee_0038951c(object, r4u_arru8_004ab850, (u32) (__UINTPTR_TYPE__) r4u_data_00253e50, 0);
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, r4u_ptr_0048aa10));
  frame.f_24 = r4u_data_0048aa14;
  r4u_callee_0041a370(object, r4u_str_004ab858, &frame.f_28);
  return;
}
