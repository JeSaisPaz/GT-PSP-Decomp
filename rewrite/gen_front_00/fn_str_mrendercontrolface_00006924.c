/* GT PSP EBOOT 0x00006924 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mrendercontrolface_00006924(GenObj_front_arg0_c0978f *object)
{
  GenFrame_00006924 frame;
  s32 state;
  GenFp_00006924_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00006924_ptr, GT_LOAD_P(GenVt_00006924_object, object->f_0)->f_108);
  gen_callee2_00381eb8(frame.f_1c, gen_str_004942dc, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee_00161b18();
  if (handle != 0)
  {
    gen_callee_00257a08(handle);
  }
  if (GT_LOAD_P(s32, object->f_38) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(s32, object->f_38));
  }
  GT_STORE_P(object->f_38_ptr1 , handle);
  return gen_calleefix1_0038450c(object, gen_arru8_004f2f14, gen_func_00006864);
}
