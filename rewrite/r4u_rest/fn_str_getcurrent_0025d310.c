/* GT PSP EBOOT 0x0025d310 - leaf helper */
#include "r4u_rest.h"

void fn_str_getcurrent_0025d310(R4uObj_0025d310_object *object)
{
  R4uFrame_0025d310 frame;
  s32 state;
  R4uFp_0025d310_ptr word;
  void *handle;
  word = GT_LOAD_FN(R4uFp_0025d310_ptr, GT_LOAD_P(R4uVt_0025d310_object, object->f_0)->f_108);
  r4u_callee_00381eb8(frame.f_1c, r4u_str_004ac1f0, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = r4u_callee_00272a94();
  if (handle != 0)
  {
    r4u_callee2_00257a08(handle);
  }
  if (GT_LOAD_P(void, object->f_38) != 0)
  {
    r4u_callee2_00257930(GT_LOAD_P(void, object->f_38));
  }
  GT_STORE_P(object->f_38 , handle);
  r4u_callee_0038450c(object, r4u_arru8_004f2f14, r4u_func_0025cf70);
  r4u_callee_00383108(object, r4u_str_004ac1fc, r4u_data_0025cfb0);
  r4u_callee_00383108(object, r4u_str_004ac208, r4u_data_0025d4a8);
  r4u_callee_00383108(object, r4u_arru8_004ac210, r4u_data_0025d1c0);
  return;
}
