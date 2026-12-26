/* GT PSP EBOOT 0x0005ec90 - leaf helper */
#include "gen_sg2_chunk2.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void fn_organizer_0005ec90(GenObj_sg2_chunk2_arg0_82100a *value)
{
  GenFrame_0005ec90 frame;
  GenObj_sg2_chunk2_0005ec90_ptr *entry;
  void *handle;
  u32 result;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  u32 result2;
  s8 *handle6;
  void *handle7;
  void *handle8;
  void *handle9;
  void *handle10;
  u32 result3;
  void *handle11;
  u32 result4;
  void *handle12;
  void *handle13;
  void *handle14;
  u32 result5;
  handle3 = ((void *) value) + 0xd8;
  handle5 = ((void *) value) + 0x600;
  handle2 = &value->f_5bc;
  handle4 = ((void *) value) + 0x5cc;
  gen_callee_e70563_00062908();
  entry = gen_callee_5578df_002bb3cc(gen_str_0049b5ac, 8);
  GT_STORE_P(value->f_90_ptr3 , (void *) entry);
  GT_STORE_P(frame.f_40 , ((void *) value) + 0x3f80);
  GT_LOAD_FN(GenVfn_0005ec90_2, GT_LOAD_P(GenVt_0005ec90_ptr, entry->f_0)->f_c)(entry);
  entry = gen_callee_5578df_002bb3cc(gen_str_0049b5c8, 8);
  GT_STORE_P(value->f_94_ptr1 , entry);
  GT_LOAD_FN(GenVfn_0005ec90_2, GT_LOAD_P(GenVt_0005ec90_ptr, entry->f_0)->f_c)(entry);
  GT_LOAD_FN(GenVfn_0005ec90_1, GT_LOAD_P(GenVt_0005ec90_obj1, ((GenObj_sg2_chunk2_0005ec90_obj1 *) GT_LOAD_P(GenObj_sg2_chunk2_0005ec90_ptr, value->f_94))->f_0)->f_30)(GT_LOAD_P(GenObj_sg2_chunk2_0005ec90_ptr, value->f_94), 0);
  GT_LOAD_FN(GenVfn_0005ec90_1, GT_LOAD_P(GenVt_0005ec90_obj2, ((GenObj_sg2_chunk2_0005ec90_obj2 *) GT_LOAD_P(void, value->f_90_ptr2))->f_0)->f_30)(GT_LOAD_P(void, value->f_90_ptr2), 0);
  handle = gen_callee_0c0786_0035e344(0x110);
  gen_callee_a66219_00107d30(handle);
  GT_STORE_P(value->f_98_ptr1 , handle);
  value->f_9c = 0;
  GT_STORE_P(value->f_58_ptr2 , ((void *) value) + 0xa0);
  result2 = gen_callee_3e952c_00059dc8();
  gen_callee_6e4d31_00127aa8(handle3, (GenObj_sg2_chunk2_arg0_82100a *) (((u8 *) value) + 0xa0), result2, 0);
  handle6 = gen_callee_b3249f_0012771c(0);
  handle7 = gen_callee_2b3ac2_0031d938(handle6);
  GT_STORE_P(value->f_36c_ptr1 , handle7);
  GT_STORE_P(value->f_5bc_ptr1 , value);
  gen_callee_1bf511_00092cc8(handle2, 0, gen_code_0005d2b8);
  gen_callee_1bf511_00092cc8(handle2, 1, gen_code_00059ee8);
  gen_callee_1bf511_00092cc8(handle2, 2, gen_code_00059ef0);
  handle8 = gen_callee_0c0786_0035e344(0x788);
  gen_callee_0bdcc9_000de9dc(handle8, value->f_90_u32);
  GT_STORE_P(value->f_5ac_ptr2 , (void *) handle8);
  gen_callee_588736_000d5c34(handle8, 0, 0x1c38);
  handle9 = gen_callee_0c0786_0035e344(100);
  gen_callee_10ee9c_0009f1b4(handle9, 4);
  GT_STORE_P(value->f_5b0_ptr1 , handle9);
  handle10 = gen_callee_0c0786_0035e344(0x44);
  gen_callee_cba2d8_000942c4(handle10);
  GT_STORE_P(value->f_5b4_ptr2 , (void *) handle10);
  gen_callee_59dc4d_00094664(handle10, GT_LOAD_P(GenObj_sg2_chunk2_GenObjNest_0005ec90_1, value->f_5b0)->f_54);
  gen_callee_47aa36_0008d4b4(GT_LOAD_P(void, frame.f_40), value->f_5ac, GT_LOAD_P(GenObj_sg2_chunk2_GenObjNest_0005ec90_1, value->f_5b0), value->f_5b4, (GenObj_sg2_chunk2_arg0_82100a *) (((u8 *) value) + 0x3f88), (GenObj_sg2_chunk2_arg0_82100a *) (((u8 *) value) + 0x3f90));
  gen_callee_287927_0008f64c(handle5);
  gen_callee_890810_00061f04((GenObj_sg2_chunk2_arg0_82100a *) (((u8 *) value) + 0x3f58), handle3, value->f_5ac, value->f_5b4, handle5);
  result = value->f_5ac;
  result3 = gen_callee_d33984_00062174();
  gen_callee_a5460f_000d60ac(result, result3);
  gen_callee_59f503_000d6eb0(value->f_5ac, GT_LOAD_P(GenObj_sg2_chunk2_GenObjNest_0005ec90_1, value->f_5b0));
  gen_callee_23494f_000d6f70(value->f_5ac, value->f_5b4);
  gen_callee_7b7a27_000d6770(value->f_5ac, gen_code_0005e7e4, value);
  gen_callee_ce4e74_000d677c(value->f_5ac, gen_code_0005d528, value);
  gen_callee_ed72ff_00092cb8(handle2);
  gen_callee_03de92_00113ee4(handle4);
  gen_callee_01259a_00113e44(handle4, handle3);
  gen_callee_e44bc3_000d5e60(value->f_5ac, handle4);
  handle11 = gen_callee_cbd921_000c13c8(frame.f_5e);
  GT_STORE_P(value->f_5f0_ptr2 , (void *) handle11);
  gen_callee_f410e3_0009467c(value->f_5b4, handle11);
  result5 = value->f_5ac;
  result4 = gen_callee_35921c_000ad340();
  handle12 = gen_callee_d48ab2_000ad350(&frame.f_5f, result4, result5);
  GT_STORE_P(value->f_5f4_ptr2 , (void *) handle12);
  gen_callee_647dab_00094684(value->f_5b4, handle12);
  entry = gen_callee_b19f10_000eb7b4(&frame.f_60, 4);
  GT_STORE_P(value->f_5f8_ptr4 , (void *) entry);
  if (entry != 0)
  {
    frame.f_54 = value->f_5ac;
    frame.f_50 = value->f_5f0;
    frame.f_4c = value->f_5f4;
    GT_LOAD_FN(GenVfn_0005ec90_3, GT_LOAD_P(GenVt_0005ec90_ptr, entry->f_0)->f_8)(entry, &frame.f_54);
  }
  gen_callee_589079_000d75cc(value->f_5ac, value->f_5f8_u32);
  handle13 = gen_callee_0c0786_0035e344(8);
  gen_callee_0f64b9_00099a58(handle13, 4);
  GT_STORE_P(value->f_5fc_ptr2 , (void *) handle13);
  gen_callee_ab2a15_000998a0(handle13, value->f_5f4, gt_u32_from_ptr((const void *)gen_func_000ad550));
  if (value->f_5f8_s32 != 0)
  {
    gen_callee_c1b691_000998a0(GT_LOAD_P(void, value->f_5fc_ptr1), value->f_5f8_s32, gen_code_0038a500);
  }
  gen_callee_172c10_0009d408(GT_LOAD_P(GenObj_sg2_chunk2_GenObjNest_0005ec90_1, value->f_5b0), gt_u32_from_ptr((const void *)gen_func_00099738), value->f_5fc);
  gen_callee_0035f6_000d6f80(value->f_5ac, (GenObj_sg2_chunk2_arg0_82100a *) (((u8 *) value) + 0x3fdc));
  gen_callee_81b387_000d6f78(value->f_5ac, (GenObj_sg2_chunk2_arg0_82100a *) (((u8 *) value) + 0x3fe4));
  gen_callee_eb42f3_000623a0((GenObj_sg2_chunk2_arg0_82100a *) (((u8 *) value) + 0x401c));
  frame.f_58 = value->f_5ac;
  value->f_45d8 = frame.f_58;
  GT_STORE_P(frame.f_5c , gen_tbl_004bb368);
  handle14 = gen_callee_0c0786_0035e344(0x38);
  gen_callee_9b18d2_0008a7bc(handle14, value->f_5ac, handle4, (GenObj_sg2_chunk2_arg0_82100a *) (((u8 *) value) + 0x3f88), (GenObj_sg2_chunk2_arg0_82100a *) (((u8 *) value) + 0x3f90), GT_LOAD_P(void, frame.f_40), handle5);
  GT_STORE_P(value->f_5b8_ptr1 , handle14);
  return;
}
