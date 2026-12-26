/* GT PSP EBOOT 0x0025e010 - leaf helper */
#include "r4u_rest.h"

void fn_str_is_alive_0025e010(R4uObj_0025e010_object *object)
{
  R4uFrame_0025e010 frame;
  s32 state;
  R4uFp_0025e010_ptr word;
  void *handle;
  word = GT_LOAD_FN(R4uFp_0025e010_ptr, GT_LOAD_P(R4uVt_0025e010_object, object->f_0)->f_108);
  r4u_callee_00381eb8(frame.f_2c, r4u_str_004ac33c, frame.f_2f);
  (*word)(object, frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), &frame.f_30);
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
  r4u_callee_0038450c(object, r4u_arru8_004f2f14, r4u_func_0025eb08);
  r4u_callee_00386004(object, r4u_arru8_004f2f24, r4u_func_00260340);
  r4u_callee_00386004(object, r4u_arru8_004f2f34, r4u_func_00260198);
  r4u_callee_0038951c(object, r4u_str_004ac344, r4u_func_0025de58, 0);
  r4u_callee_00383108(object, r4u_str_004ac350, r4u_func_00260198);
  r4u_callee_00383108(object, r4u_arru8_004ac358, r4u_func_002602c8);
  return;
}
