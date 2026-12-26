/* GT PSP EBOOT 0x00050eb4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_deepcopy_00050eb4(GenObj_front_04_arg0_418d16 *object)
{
  GenFrame_00050eb4 frame;
  s32 state;
  GenFp_00050eb4_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_00050eb4_ptr, GT_LOAD_P(GenVt_00050eb4_object, object->f_0)->f_108);
  gen_callee_fedb89_00381eb8(frame.f_1c, gen_str_0049a188, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  state2 = gen_callee_4ef2fb_00272a94();
  if (state2 != 0)
  {
    gen_callee_7ab760_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee_7f1271_00257930(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x38))));
  }
  object->f_38 = state2;
  gen_callee_05808a_fixe8e207_0038450c(object, gen_arru8_004f2f14, gen_func_00051698);
  gen_callee_8e5863_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00054090));
  gen_callee_4df4b3_00383108(object, gen_str_0049a1c4, gt_u32_from_ptr((const void *)gen_func_000516d8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a1d0, gt_u32_from_ptr((const void *)gen_func_000508b0));
  gen_callee_0114d9_fix02483b_00382fb0(object, gen_str_0049a1d8, gen_func_0005176c);
  gen_callee_4df4b3_00383108(object, gen_str_0049a1e0, gt_u32_from_ptr((const void *)gen_func_00050908));
  gen_callee_4df4b3_00383108(object, gen_str_0049a1ec, gt_u32_from_ptr((const void *)gen_func_000509c4));
  gen_callee_4df4b3_00383108(object, gen_str_0049a200, gt_u32_from_ptr((const void *)gen_func_000517b4));
  gen_callee_4df4b3_00383108(object, gen_str_0049a20c, gt_u32_from_ptr((const void *)gen_func_000518f8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a218, gt_u32_from_ptr((const void *)gen_func_00051990));
  gen_callee_4df4b3_00383108(object, gen_str_0049a224, gt_u32_from_ptr((const void *)gen_func_00051b74));
  gen_callee_4df4b3_00383108(object, gen_str_0049a234, gt_u32_from_ptr((const void *)gen_func_00050a78));
  gen_callee_4df4b3_00383108(object, gen_str_0049a248, gt_u32_from_ptr((const void *)gen_func_00050acc));
  gen_callee_4df4b3_00383108(object, gen_str_0049a258, gt_u32_from_ptr((const void *)gen_func_00051c68));
  gen_callee_4df4b3_00383108(object, gen_str_0049a26c, gt_u32_from_ptr((const void *)gen_func_00051d78));
  gen_callee_4df4b3_00383108(object, gen_str_0049a284, gt_u32_from_ptr((const void *)gen_func_00051e54));
  gen_callee_4df4b3_00383108(object, gen_str_0049a298, gt_u32_from_ptr((const void *)gen_func_00051f30));
  gen_callee_4df4b3_00383108(object, gen_str_0049a2a8, gt_u32_from_ptr((const void *)gen_func_000514d8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a2bc, gt_u32_from_ptr((const void *)gen_func_0005200c));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a2cc, gt_u32_from_ptr((const void *)gen_func_000520b8), gt_u32_from_ptr((const void *)gen_func_000520b8));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a2d4, gt_u32_from_ptr((const void *)gen_func_000521b0), gt_u32_from_ptr((const void *)gen_func_000521b0));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a2dc, gt_u32_from_ptr((const void *)gen_func_000522a8), gt_u32_from_ptr((const void *)gen_func_000522a8));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a2ec, gt_u32_from_ptr((const void *)gen_func_000523a0), gt_u32_from_ptr((const void *)gen_func_000523a0));
  gen_callee_4df4b3_00383108(object, gen_str_0049a2f4, gt_u32_from_ptr((const void *)gen_func_000524b0));
  gen_callee_753dff_0038951c(object, gen_str_0049a300, gt_u32_from_ptr((const void *)gen_func_00052544), 0);
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a310, gt_u32_from_ptr((const void *)gen_func_000525d8), gt_u32_from_ptr((const void *)gen_func_000525d8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a320, gt_u32_from_ptr((const void *)gen_func_00050b20));
  gen_callee_4df4b3_00383108(object, gen_str_0049a338, gt_u32_from_ptr((const void *)gen_func_00050b74));
  gen_callee_4df4b3_00383108(object, gen_str_0049a344, gt_u32_from_ptr((const void *)gen_func_00050bc8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a34c, gt_u32_from_ptr((const void *)gen_func_000526e8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a358, gt_u32_from_ptr((const void *)gen_func_000527f4));
  gen_callee_4df4b3_00383108(object, gen_str_0049a368, gt_u32_from_ptr((const void *)gen_func_000529cc));
  gen_callee_4df4b3_00383108(object, gen_str_0049a374, gt_u32_from_ptr((const void *)gen_func_00052ad8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a384, gt_u32_from_ptr((const void *)gen_func_00052cb0));
  gen_callee_4df4b3_00383108(object, gen_str_0049a390, gt_u32_from_ptr((const void *)gen_func_00052d40));
  gen_callee_4df4b3_00383108(object, gen_str_0049a3a0, gt_u32_from_ptr((const void *)gen_func_00052e5c));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a3a8, gt_u32_from_ptr((const void *)gen_func_00052ef8), gt_u32_from_ptr((const void *)gen_func_00052ef8));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a3b8, gt_u32_from_ptr((const void *)gen_func_00052ff8), gt_u32_from_ptr((const void *)gen_func_00052ff8));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a3cc, gt_u32_from_ptr((const void *)gen_func_000530f8), gt_u32_from_ptr((const void *)gen_func_000530f8));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a3e0, gt_u32_from_ptr((const void *)gen_func_000531f8), gt_u32_from_ptr((const void *)gen_func_000531f8));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a3f0, gt_u32_from_ptr((const void *)gen_func_000532f8), gt_u32_from_ptr((const void *)gen_func_000532f8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a410, gt_u32_from_ptr((const void *)gen_func_00050c1c));
  gen_callee_9e3c2e_003838e8(object, gen_str_0049a420, gt_u32_from_ptr((const void *)gen_func_000533f8), gt_u32_from_ptr((const void *)gen_func_000533f8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a42c, gt_u32_from_ptr((const void *)gen_func_000534f0));
  gen_callee_4df4b3_00383108(object, gen_str_0049a438, gt_u32_from_ptr((const void *)gen_func_00053584));
  gen_callee_4df4b3_fixde3f46_00383108(object, gen_str_0049a448, gen_func_00053618);
  gen_callee_4df4b3_00383108(object, gen_str_0049a45c, gt_u32_from_ptr((const void *)gen_func_0005365c));
  gen_callee_4df4b3_00383108(object, gen_str_0049a46c, gt_u32_from_ptr((const void *)gen_func_00053704));
  gen_callee_4df4b3_00383108(object, gen_str_0049a480, gt_u32_from_ptr((const void *)gen_func_00053798));
  gen_callee_4df4b3_00383108(object, gen_str_0049a48c, gt_u32_from_ptr((const void *)gen_func_000538b0));
  gen_callee_4df4b3_00383108(object, gen_str_0049a494, gt_u32_from_ptr((const void *)gen_func_0005394c));
  gen_callee_4df4b3_00383108(object, gen_str_0049a4a0, gt_u32_from_ptr((const void *)gen_func_000539e8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a4b8, gt_u32_from_ptr((const void *)gen_func_000539e8));
  gen_callee_4df4b3_00383108(object, gen_str_0049a4c0, gt_u32_from_ptr((const void *)gen_func_00053a78));
  gen_callee_372a66_0004b808(object);
  return gen_callee_4df4b3_fixde3f46_00383108(object, gen_arru8_0049a4cc, gen_func_0005068c);
}
