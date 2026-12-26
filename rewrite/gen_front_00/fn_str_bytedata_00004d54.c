/* GT PSP EBOOT 0x00004d54 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_bytedata_00004d54(GenObj_front_arg0_68e1c0 *object)
{
  GenFrame_00004d54 frame;
  s32 state;
  GenFp_00004d54_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_00004d54_ptr, GT_LOAD_P(GenVt_00004d54_object, object->f_0)->f_108);
  gen_callee2_00381eb8(frame.f_1c, gen_str_004940c0, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  handle = gen_callee_00272a94();
  if (handle != 0)
  {
    gen_callee_00257a08(handle);
  }
  if (GT_LOAD_P(s32, object->f_38) != 0)
  {
    gen_callee_00257930(GT_LOAD_P(s32, object->f_38));
  }
  GT_STORE_P(object->f_38_ptr1 , handle);
  gen_callee_003838e8(object, gen_arru8_004940cc, gt_u32_from_ptr((const void *)gen_func_00004bc8), gt_u32_from_ptr((const void *)gen_func_00004bc8));
  return gen_callee_003838e8(object, gen_str_004940d0, gt_u32_from_ptr((const void *)gen_func_00004c48), gt_u32_from_ptr((const void *)gen_func_00004c48));
}
