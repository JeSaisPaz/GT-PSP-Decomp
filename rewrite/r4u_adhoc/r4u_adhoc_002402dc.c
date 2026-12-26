/* GT PSP EBOOT 0x002402dc - leaf helper */
#include "r4u_adhoc.h"

u32 r4u_adhoc_002402dc(R4uObj_002402dc_object *object)
{
  R4uFrame_002402dc frame;
  s32 state;
  R4uFp_002402dc_ptr word;
  void *handle;
  word = GT_LOAD_FN(R4uFp_002402dc_ptr, GT_LOAD_P(R4uVt_002402dc_object, object->f_0)->f_108);
  r4u_callee_00381eb8(frame.f_1c, r4u_str_004a9d98, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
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
  r4u_callee_00382fb0(object, r4u_str_004a9da0, (u32) (__UINTPTR_TYPE__) r4u_func_0024012c);
  return r4u_callee_00382fb0(object, r4u_str_004a9da8, (u32) (__UINTPTR_TYPE__) r4u_func_0023ff60);
}
