/* GT PSP EBOOT 0x002b0ee8 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002b0ee8(R5uObj_002b0ee8_object *object)
{
  R5uFrame_002b0ee8 frame;
  s32 state;
  R5uFp_002b0ee8_ptr word;
  void *handle;
  word = GT_LOAD_FN(R5uFp_002b0ee8_ptr, GT_LOAD_P(R5uVt_002b0ee8_object, object->f_0)->f_108);
  r5u_callee_00381eb8(frame.f_1c, r5u_str_004afe70, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != r5u_arru8_00570fd0) && ((state = r5u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r5u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = r5u_callee2_00272a94();
  if (handle != 0)
  {
    r5u_callee2_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    r5u_callee2_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  r5u_callee_00383108(object, r5u_str_004afe78, (u32) (__UINTPTR_TYPE__) r5u_func_002b0e18);
  return r5u_callee_00383108(object, r5u_str_004afe80, (u32) (__UINTPTR_TYPE__) r5u_func_002b0cec);
}
