/* GT PSP EBOOT 0x0026b010 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 fn_str_downcase_0026b010(GenObj_26_b_arg0_c314e4 *object)
{
  GenFrame_0026b010 frame;
  s32 state;
  GenFp_0026b010_ptr word;
  s32 state2;
  word = GT_LOAD_FN(GenFp_0026b010_ptr, GT_LOAD_P(GenVt_0026b010_object, object->f_0)->f_108);
  gen_callee_00381eb8(&frame.f_5c, gen_str_004ac7cc, frame.f_5f);
  (*word)(object, &frame.f_5c);
  if (((GT_LOAD_P(u8, frame.f_5c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_5c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_5c) + (-0xc), &frame.f_60);
  }
  state2 = gen_callee_00272a94();
  if (state2 != 0)
  {
    gen_callee_00257a08(state2);
  }
  if (object->f_38 != 0)
  {
    gen_callee_00257930(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x38))));
  }
  object->f_38 = state2;
  gen_callee_0038450c(object, gen_arru8_004f2f14, gt_u32_from_ptr((const void *)gen_func_00269378));
  gen_callee_00386004(object, gen_arru8_004f2f24, gt_u32_from_ptr((const void *)gen_func_00269e64));
  gen_callee_003838e8(object, gen_str_004ac7d4, gen_code_00267f78, gen_code_00267f78);
  gen_callee_0038951c(object, gen_arru8_004ac7dc, gt_u32_from_ptr((const void *)gen_func_00268620), 0);
  gen_callee_00383108(object, gen_arru8_004ac7e4, gt_u32_from_ptr((const void *)gen_func_00269f48));
  gen_callee_00383108(object, gen_str_004ac7e8, gt_u32_from_ptr((const void *)gen_func_0026b704));
  gen_callee_00383108(object, gen_str_004ac7f0, gt_u32_from_ptr((const void *)gen_func_0026a0dc));
  gen_callee_00383108(object, gen_str_004ac7f8, gt_u32_from_ptr((const void *)gen_func_00268fc0));
  gen_callee_00383108(object, gen_str_004ac800, gt_u32_from_ptr((const void *)gen_func_0026b9ec));
  gen_callee_00383108(object, gen_str_004ac808, gt_u32_from_ptr((const void *)gen_func_0026bbd0));
  gen_callee_00383108(object, gen_str_004ac814, gt_u32_from_ptr((const void *)gen_func_0026910c));
  gen_callee_00383108(object, gen_str_004ac81c, gt_u32_from_ptr((const void *)gen_func_0026a3d0));
  gen_callee_00383108(object, gen_str_004ac828, gt_u32_from_ptr((const void *)gen_func_0026a3d0));
  gen_callee_00383108(object, gen_str_004ac834, gt_u32_from_ptr((const void *)gen_func_0026a5b0));
  gen_callee_00383108(object, gen_str_004ac83c, gt_u32_from_ptr((const void *)gen_func_0026a5b0));
  gen_callee_00383108(object, gen_str_004ac848, gt_u32_from_ptr((const void *)gen_func_002686b0));
  gen_callee_00383108(object, gen_str_004ac850, gt_u32_from_ptr((const void *)gen_func_002687d0));
  gen_callee_00383108(object, gen_str_004ac858, gt_u32_from_ptr((const void *)gen_func_002688f0));
  gen_callee_00383108(object, gen_str_004ac860, gt_u32_from_ptr((const void *)gen_func_00268a10));
  gen_callee_00383108(object, gen_str_004ac86c, gt_u32_from_ptr((const void *)gen_func_00268b30));
  gen_callee_00383108(object, gen_str_004ac874, gt_u32_from_ptr((const void *)gen_func_00268c50));
  gen_callee_00383108(object, gen_str_004ac87c, gt_u32_from_ptr((const void *)gen_func_00268d70));
  gen_callee_00383108(object, gen_str_004ac884, gt_u32_from_ptr((const void *)gen_func_00268e98));
  gen_callee_00383108(object, gen_str_004ac88c, gt_u32_from_ptr((const void *)gen_func_0026a7b8));
  gen_callee_00383108(object, gen_arru8_004ac89c, gt_u32_from_ptr((const void *)gen_func_0026a974));
  gen_callee_00383108(object, gen_arru8_004ac8a4, gt_u32_from_ptr((const void *)gen_func_0026ab58));
  gen_callee_00383108(object, gen_arru8_004ac8ac, gt_u32_from_ptr((const void *)gen_func_0026ad00));
  gen_callee_00383108(object, gen_str_004ac8b4, gt_u32_from_ptr((const void *)gen_func_0026ae88));
  GT_STORE_P(frame.f_20 , GT_LOAD_P(void, gen_ptr_0048ae40));
  frame.f_1c = gen_data_0048ae44;
  gen_callee_004209b0(object, gen_arru8_004f2fd0, &frame.f_20);
  GT_STORE_P(frame.f_28 , GT_LOAD_P(void, gen_ptr_0048ae38));
  frame.f_24 = gen_data_0048ae3c;
  gen_callee_004209b0(object, gen_arru8_004f2f78, &frame.f_28);
  GT_STORE_P(frame.f_30 , GT_LOAD_P(void, gen_ptr_0048ae30));
  frame.f_2c = gen_data_0048ae34;
  gen_callee_004209b0(object, gen_arru8_004f2fc0, &frame.f_30);
  GT_STORE_P(frame.f_38 , GT_LOAD_P(void, gen_ptr_0048ae28));
  frame.f_34 = gen_data_0048ae2c;
  gen_callee_004209b0(object, gen_arru8_004f2f9c, &frame.f_38);
  GT_STORE_P(frame.f_40 , GT_LOAD_P(void, gen_ptr_0048ae20));
  frame.f_3c = gen_data_0048ae24;
  gen_callee_004209b0(object, gen_arru8_004f2fb8, &frame.f_40);
  GT_STORE_P(frame.f_48 , GT_LOAD_P(void, gen_ptr_0048ae18));
  frame.f_44 = gen_data_0048ae1c;
  gen_callee_004209b0(object, gen_arru8_004f2fbc, &frame.f_48);
  GT_STORE_P(frame.f_50 , GT_LOAD_P(void, gen_ptr_0048ae10));
  frame.f_4c = gen_data_0048ae14;
  gen_callee_004209b0(object, gen_arru8_004f2fa8, &frame.f_50);
  GT_STORE_P(frame.f_58 , GT_LOAD_P(void, gen_ptr_0048ae08));
  frame.f_54 = gen_data_0048ae0c;
  return gen_callee_004209b0(object, gen_arru8_004f2fb0, &frame.f_58);
}
