/* GT PSP EBOOT 0x002af034 - leaf helper */
#include "r5u_core.h"

u32 fn_str_readchar_002af034(R5uObj_002af034_object *object)
{
  R5uFrame_002af034 frame;
  s32 state;
  R5uFp_002af034_ptr word;
  void *handle;
  word = GT_LOAD_FN(R5uFp_002af034_ptr, GT_LOAD_P(R5uVt_002af034_object, object->f_0)->f_108);
  r5u_callee_00381eb8(frame.f_1c, r5u_str_004afbd8, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = r5u_callee_0026cc44();
  if (handle != 0)
  {
    r5u_callee2_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    r5u_callee2_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  r5u_callee_0038450c(object, r5u_arru8_004f2f14, (u32) (__UINTPTR_TYPE__) r5u_func_002aef70);
  r5u_callee2_00386004(object, r5u_arru8_004f2f24, r5u_code_002aee20);
  r5u_callee_00383108(object, r5u_str_004afbe4, (u32) (__UINTPTR_TYPE__) r5u_data_002af168);
  return r5u_callee_00383108(object, r5u_str_004afbf0, (u32) (__UINTPTR_TYPE__) r5u_data_002af420);
}
