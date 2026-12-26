/* GT PSP EBOOT 0x0024ec1c - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024ec1c(R4uObj_0024ec1c_object *object)
{
  R4uFrame_0024ec1c frame;
  s32 state;
  R4uFp_0024ec1c_ptr word;
  void *handle;
  word = GT_LOAD_FN(R4uFp_0024ec1c_ptr, GT_LOAD_P(R4uVt_0024ec1c_object, object->f_0)->f_108);
  r4u_callee_00381eb8(frame.f_2c, r4u_str_004ab4a8, frame.f_2f);
  (*word)(object, frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee2_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), &frame.f_30);
  }
  handle = r4u_callee_00277c7c();
  if (handle != 0)
  {
    r4u_callee_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    r4u_callee_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  r4u_callee_00386004(object, r4u_arru8_004f2fe0, (u32) (__UINTPTR_TYPE__) r4u_func_0024ef9c);
  r4u_callee_00386004(object, r4u_arru8_004f2f34, (u32) (__UINTPTR_TYPE__) r4u_func_0024ef9c);
  return r4u_callee_00383108(object, r4u_str_004ab518, (u32) (__UINTPTR_TYPE__) r4u_func_0024eec4);
}
