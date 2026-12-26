/* GT PSP EBOOT 0x0002106c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_checkout_0002106c(GenObj_front02_arg0_493306 *object)
{
  GenFrame_0002106c frame;
  s32 state;
  GenFp_0002106c_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0002106c_ptr, GT_LOAD_P(GenVt_0002106c_object, object->f_0)->f_108);
  gen_callee_00381eb8(frame.f_1c, gen_str_00495b4c, frame.f_1f);
  (*word)(object, frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
  }
  state2 = gen_callee_00272a94();
  if (state2 != 0)
  {
    gen_callee_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee_00257930(object->f_38);
  }
  object->f_38 = state2;
  gen_callee_0038450c(object, gen_arru8_004f2f14, gen_code_00021808);
  gen_callee_00386004(object, gen_arru8_004f2f24, gen_code_00020710);
  gen_callee_00383108(object, gen_str_00495b94, gt_u32_from_ptr((const void *)gen_func_00020e88));
  gen_callee_00383108(object, gen_str_00495ba4, gt_u32_from_ptr((const void *)gen_func_00021848));
  gen_callee_00383108(object, gen_str_00495bb0, gt_u32_from_ptr((const void *)gen_func_000218d4));
  gen_callee_00383108(object, gen_str_00495bbc, gt_u32_from_ptr((const void *)gen_func_00020e38));
  gen_callee_00383108(object, gen_str_00495bc8, gt_u32_from_ptr((const void *)gen_func_00020da0));
  gen_callee_00383108(object, gen_str_00495bd8, gt_u32_from_ptr((const void *)gen_func_00021960));
  gen_callee_00383108(object, gen_str_00495be8, gt_u32_from_ptr((const void *)gen_func_00021ae8));
  gen_callee_00383108(object, gen_str_00495bf0, gt_u32_from_ptr((const void *)gen_func_00020d50));
  gen_callee_00383108(object, gen_str_00495bfc, gt_u32_from_ptr((const void *)gen_func_00021b74));
  gen_callee_00383108(object, gen_str_00495c10, gt_u32_from_ptr((const void *)gen_func_00020d00));
  gen_callee_00383108(object, gen_str_00495c20, gt_u32_from_ptr((const void *)gen_func_00021c00));
  gen_callee_00383108(object, gen_str_00495c30, gt_u32_from_ptr((const void *)gen_func_00020cb0));
  gen_callee_00383108(object, gen_str_00495c38, gt_u32_from_ptr((const void *)gen_func_00021fe4));
  gen_callee_00383108(object, gen_str_00495c44, gt_u32_from_ptr((const void *)gen_func_00020c60));
  gen_callee_00383108(object, gen_str_00495c54, gt_u32_from_ptr((const void *)gen_func_00022070));
  gen_callee_00383108(object, gen_str_00495c60, gt_u32_from_ptr((const void *)gen_func_00020c10));
  gen_callee_00383108(object, gen_str_00495c70, gt_u32_from_ptr((const void *)gen_func_00020bc0));
  gen_callee_00383108(object, gen_str_00495c84, gt_u32_from_ptr((const void *)gen_func_00020b70));
  gen_callee_00383108(object, gen_str_00495c9c, gt_u32_from_ptr((const void *)gen_func_00020b20));
  gen_callee_00383108(object, gen_str_00495cb8, gt_u32_from_ptr((const void *)gen_func_000220fc));
  gen_callee_00383108(object, gen_str_00495cd0, gt_u32_from_ptr((const void *)gen_func_00020ad0));
  gen_callee_00383108(object, gen_str_00495ce4, gt_u32_from_ptr((const void *)gen_func_000221cc));
  gen_callee_00383108(object, gen_str_00495cf8, gt_u32_from_ptr((const void *)gen_func_0002229c));
  gen_callee_00383108(object, gen_str_00495d08, gt_u32_from_ptr((const void *)gen_func_00022328));
  gen_callee_00383108(object, gen_str_00495d24, gt_u32_from_ptr((const void *)gen_func_000223b4));
  gen_callee_00383108(object, gen_str_00495d38, gt_u32_from_ptr((const void *)gen_func_00022440));
  gen_callee_00383108(object, gen_str_00495d4c, gt_u32_from_ptr((const void *)gen_func_0002250c));
  gen_callee_00383108(object, gen_str_00495d64, gt_u32_from_ptr((const void *)gen_func_00022628));
  gen_callee_00383108(object, gen_str_00495d7c, gt_u32_from_ptr((const void *)gen_func_00022700));
  gen_callee_00383108(object, gen_str_00495d94, gt_u32_from_ptr((const void *)gen_func_000209f8));
  gen_callee_00383108(object, gen_str_00495dac, gt_u32_from_ptr((const void *)gen_func_000227d0));
  gen_callee_00383108(object, gen_str_00495dbc, gt_u32_from_ptr((const void *)gen_func_00020924));
  gen_callee_00383108(object, gen_str_00495dcc, gt_u32_from_ptr((const void *)gen_func_0002289c));
  gen_callee_00383108(object, gen_str_00495ddc, gt_u32_from_ptr((const void *)gen_func_00022968));
  gen_callee_00383108(object, gen_str_00495df4, gt_u32_from_ptr((const void *)gen_func_00022a4c));
  gen_callee_00383108(object, gen_str_00495e0c, gt_u32_from_ptr((const void *)gen_func_00022b80));
  gen_callee_00383108(object, gen_str_00495e28, gt_u32_from_ptr((const void *)gen_func_00022c50));
  gen_callee_00383108(object, gen_str_00495e48, gt_u32_from_ptr((const void *)gen_func_00022d9c));
  gen_callee_00383108(object, gen_str_00495e64, gt_u32_from_ptr((const void *)gen_func_00022e68));
  gen_callee_00383108(object, gen_str_00495e80, gt_u32_from_ptr((const void *)gen_func_00022fb8));
  gen_callee_00383108(object, gen_str_00495e9c, gt_u32_from_ptr((const void *)gen_func_000230e8));
  gen_callee_00383108(object, gen_str_00495eb8, gt_u32_from_ptr((const void *)gen_func_00023200));
  gen_callee_00383108(object, gen_str_00495ed4, gt_u32_from_ptr((const void *)gen_func_0002336c));
  gen_callee_00383108(object, gen_str_00495ef0, gt_u32_from_ptr((const void *)gen_func_000234c0));
  gen_callee_00383108(object, gen_str_00495f08, gt_u32_from_ptr((const void *)gen_func_0002358c));
  gen_callee_00383108(object, gen_str_00495f24, gt_u32_from_ptr((const void *)gen_func_00023658));
  gen_callee_00383108(object, gen_str_00495f38, gt_u32_from_ptr((const void *)gen_func_00023758));
  gen_callee_00383108(object, gen_str_00495f4c, gt_u32_from_ptr((const void *)gen_func_00023890));
  gen_callee_00383108(object, gen_str_00495f60, gt_u32_from_ptr((const void *)gen_func_000239a4));
  gen_callee_00383108(object, gen_str_00495f7c, gt_u32_from_ptr((const void *)gen_func_00023ab4));
  gen_callee_00383108(object, gen_str_00495f94, gt_u32_from_ptr((const void *)gen_func_00023b98));
  gen_callee_00383108(object, gen_str_00495fac, gt_u32_from_ptr((const void *)gen_func_00023d0c));
  gen_callee_00383108(object, gen_str_00495fc4, gt_u32_from_ptr((const void *)gen_func_00023e7c));
  gen_callee_00383108(object, gen_str_00495fe0, gt_u32_from_ptr((const void *)gen_func_00023f50));
  gen_callee_00383108(object, gen_str_00495ffc, gt_u32_from_ptr((const void *)gen_func_00024024));
  gen_callee_00383108(object, gen_str_00496018, gt_u32_from_ptr((const void *)gen_func_000240f8));
  gen_callee_00383108(object, gen_str_00496038, gt_u32_from_ptr((const void *)gen_func_000241cc));
  gen_callee_00383108(object, gen_str_00496058, gt_u32_from_ptr((const void *)gen_func_000242a0));
  gen_callee_003838e8(object, gen_str_00496074, gt_u32_from_ptr((const void *)gen_func_00024374), gt_u32_from_ptr((const void *)gen_func_00024374));
  gen_callee_003838e8(object, gen_str_00496080, gt_u32_from_ptr((const void *)gen_func_00024494), gt_u32_from_ptr((const void *)gen_func_00024494));
  gen_callee_003838e8(object, gen_str_00496090, gt_u32_from_ptr((const void *)gen_func_000245ac), gt_u32_from_ptr((const void *)gen_func_000245ac));
  gen_callee_003838e8(object, gen_str_004960a0, gt_u32_from_ptr((const void *)gen_func_000246b8), gt_u32_from_ptr((const void *)gen_func_000246b8));
  gen_callee_003838e8(object, gen_str_004960b4, gt_u32_from_ptr((const void *)gen_func_000247c4), gt_u32_from_ptr((const void *)gen_func_000247c4));
  gen_callee_003838e8(object, gen_str_004960cc, gt_u32_from_ptr((const void *)gen_func_000248dc), gt_u32_from_ptr((const void *)gen_func_000248dc));
  gen_callee_003838e8(object, gen_str_004960e0, gt_u32_from_ptr((const void *)gen_func_0002497c), gt_u32_from_ptr((const void *)gen_func_0002497c));
  gen_callee_003838e8(object, gen_str_004960f8, gt_u32_from_ptr((const void *)gen_func_00024a1c), gt_u32_from_ptr((const void *)gen_func_00024a1c));
  gen_callee_003838e8(object, gen_str_00496108, gt_u32_from_ptr((const void *)gen_func_00024abc), gt_u32_from_ptr((const void *)gen_func_00024abc));
  gen_callee_003838e8(object, gen_str_00496114, gt_u32_from_ptr((const void *)gen_func_00024ba4), gt_u32_from_ptr((const void *)gen_func_00024ba4));
  return gen_callee_003838e8(object, gen_str_00496124, gt_u32_from_ptr((const void *)gen_func_00024c8c), gt_u32_from_ptr((const void *)gen_func_00024c8c));
}
