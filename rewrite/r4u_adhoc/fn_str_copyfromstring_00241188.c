/* GT PSP EBOOT 0x00241188 - leaf helper */
#include "r4u_adhoc.h"

u32 fn_str_copyfromstring_00241188(R4uObj_00241188_object *object)
{
  R4uFrame_00241188 frame;
  s32 state;
  R4uFp_00241188_ptr word;
  void *handle;
  word = GT_LOAD_FN(R4uFp_00241188_ptr, GT_LOAD_P(R4uVt_00241188_object, object->f_0)->f_108);
  r4u_callee_00381eb8(&frame.f_2c, r4u_str_004a9e28, frame.f_2f);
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
  r4u_callee_0038450c(object, r4u_arru8_004f2f14, (u32) (__UINTPTR_TYPE__) r4u_func_0024109c);
  r4u_callee_00386004(object, r4u_arru8_004f2f24, (u32) (__UINTPTR_TYPE__) r4u_func_002409f8);
  r4u_callee_0038951c(object, r4u_arru8_004a9e5c, (u32) (__UINTPTR_TYPE__) r4u_func_00240adc, 0);
  r4u_callee_00383108(object, r4u_str_004a9e64, (u32) (__UINTPTR_TYPE__) r4u_func_00240b64);
  r4u_callee_00383108(object, r4u_str_004a9e6c, (u32) (__UINTPTR_TYPE__) r4u_func_00241330);
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, r4u_ptr_0048a86c));
  frame.f_1c = r4u_data_0048a870;
  r4u_callee_00418854(object, r4u_arru8_004f2fc0, &frame.f_20);
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, r4u_ptr_0048a864));
  frame.f_24 = r4u_data_0048a868;
  return r4u_callee_00418854(object, r4u_arru8_004f2f9c, &frame.f_28);
}
