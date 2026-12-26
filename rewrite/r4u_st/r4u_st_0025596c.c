/* GT PSP EBOOT 0x0025596c - leaf helper */
#include "r4u_st.h"

u32 r4u_st_0025596c(R4uObj_0025596c_object *object)
{
  R4uFrame_0025596c frame;
  s32 state;
  R4uFp_0025596c_ptr word;
  void *handle;
  word = GT_LOAD_FN(R4uFp_0025596c_ptr, GT_LOAD_P(R4uVt_0025596c_object, object->f_0)->f_108);
  r4u_callee_00381eb8(frame.f_1c, r4u_str_004ab9f8, frame.f_1f);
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
  return r4u_callee2_0038450c(object, r4u_arru8_004f2f14, r4u_code_00255a58);
}
