/* GT PSP EBOOT 0x0024fd4c - leaf helper */
#include "r4u_st.h"

u32 fn_str_ststructure_0024fd4c(R4uObj_0024fd4c_object *object)
{
  R4uFrame_0024fd4c frame;
  s32 state;
  R4uFp_0024fd4c_ptr word;
  void *handle;
  word = GT_LOAD_FN(R4uFp_0024fd4c_ptr, GT_LOAD_P(R4uVt_0024fd4c_object, object->f_0)->f_108);
  r4u_callee_00381eb8(&frame.f_2c, r4u_str_004ab5a0, frame.f_2f);
  (*word)(object, &frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  handle = r4u_callee_0024e61c();
  if (handle != 0)
  {
    r4u_callee_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    r4u_callee_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  r4u_callee_0038450c(object, r4u_arru8_004f2f14, (u32) (__UINTPTR_TYPE__) r4u_func_00250fa4);
  r4u_callee_00386004(object, r4u_arru8_004f2f24, (u32) (__UINTPTR_TYPE__) r4u_data_0024fc58);
  r4u_callee_00383108(object, r4u_str_004ab5ac, (u32) (__UINTPTR_TYPE__) r4u_data_0024f814);
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, r4u_ptr_0048a9c0));
  frame.f_1c = r4u_data_0048a9c4;
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, r4u_ptr_0048a9b8));
  frame.f_24 = r4u_data_0048a9bc;
  return r4u_callee_00419cac(object, r4u_str_004ab5b4, &frame.f_20, &frame.f_28);
}
