/* GT PSP EBOOT 0x000083a8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_msceneface_000083a8(GenObj_front_arg0_a2ea94 *object)
{
  GenFrame_000083a8 frame;
  s32 state;
  GenFp_000083a8_ptr word;
  void *handle;
  word = GT_LOAD_FN(GenFp_000083a8_ptr, GT_LOAD_P(GenVt_000083a8_object, object->f_0)->f_108);
  gen_callee2_00381eb8(frame.f_1c, gen_str_0049448c, frame.f_1f);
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
  gen_calleefix1_0038450c(object, gen_arru8_004f2f14, gen_func_00384fb8);
  gen_callee2_00383108(object, gen_str_004944b0, gt_u32_from_ptr((const void *)gen_func_00008f40));
  gen_callee2_00383108(object, gen_str_004944c0, gt_u32_from_ptr((const void *)gen_func_00008e2c));
  gen_callee2_00383108(object, gen_str_004944cc, gt_u32_from_ptr((const void *)gen_func_00008d18));
  gen_callee2_00383108(object, gen_str_004944dc, gt_u32_from_ptr((const void *)gen_func_00009278));
  gen_callee2_00383108(object, gen_str_004944ec, gt_u32_from_ptr((const void *)gen_func_00008134));
  gen_callee2_00383108(object, gen_str_00494500, gt_u32_from_ptr((const void *)gen_func_000081dc));
  gen_callee2_00383108(object, gen_str_0049451c, gt_u32_from_ptr((const void *)gen_func_00008b68));
  gen_callee2_00383108(object, gen_str_00494530, gt_u32_from_ptr((const void *)gen_func_000089b8));
  gen_callee2_00383108(object, gen_str_0049454c, gt_u32_from_ptr((const void *)gen_func_00008840));
  return gen_callee2_00383108(object, gen_str_00494560, gt_u32_from_ptr((const void *)gen_func_000082d4));
}
