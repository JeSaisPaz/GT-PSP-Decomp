/* GT PSP EBOOT 0x00254ce8 - leaf helper */
#include "r4u_st.h"

u32 fn_str_stobject_00254ce8(R4uObj_00254ce8_object *object)
{
  R4uFrame_00254ce8 frame;
  s32 state;
  R4uFp_00254ce8_ptr word;
  void *handle;
  word = GT_LOAD_FN(R4uFp_00254ce8_ptr, GT_LOAD_P(R4uVt_00254ce8_object, object->f_0)->f_108);
  r4u_callee_00381eb8(frame.f_1c, r4u_str_004ab8d8, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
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
  r4u_callee_003f9550(object, r4u_arru8_004f2f14, (u32) (__UINTPTR_TYPE__) r4u_data_00255014);
  return r4u_callee_00386004(object, r4u_arru8_004f2f24, (u32) (__UINTPTR_TYPE__) r4u_data_00254c2c);
}
