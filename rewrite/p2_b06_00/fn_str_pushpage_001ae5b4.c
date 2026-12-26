/* GT PSP EBOOT 0x001ae5b4 - leaf helper */
#include "p2_b06_00.h"
u32 fn_str_pushpage_001ae5b4(Arg0Object_e7f08d *object)
{
  Frame_001ae5b4 frame;
  s32 state;
  FnPtr_001ae5b4_ptr word;
  s32 status;
  word = GT_LOAD_FN(FnPtr_001ae5b4_ptr, GT_LOAD_P(Vtable_001ae5b4_object, object->ptr_0)->ptr_108);
  FUN_00381eb8(&frame.slot_fc, gen_str_004a10c4, frame.slot_ff);
  (*word)(object, &frame.slot_fc);
  if (((GT_LOAD_P(u8, frame.slot_fc) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_fc) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_fc) + (-0xc), &frame.slot_100);
  }
  status = FUN_00272a94();
  if (status != 0)
  {
    FUN_00257a08(status);
  }
  if (object->s32_38 != 0)
  {
    FUN_fix7dea33_00257930(object->s32_38);
  }
  object->s32_38 = status;
  FUN_00383108(object, gen_str_004a1200, gt_u32_from_ptr((const void *)gen_func_001ae324));
  FUN_00383108(object, gen_str_004a120c, gt_u32_from_ptr((const void *)gen_func_001ae014));
  FUN_00383108(object, gen_str_004a1218, gt_u32_from_ptr((const void *)gen_func_001add10));
  FUN_00383108(object, gen_str_004a1224, gt_u32_from_ptr((const void *)gen_func_001abe00));
  FUN_00383108(object, gen_str_004a1230, gt_u32_from_ptr((const void *)gen_func_001ad820));
  GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_004888d8));
  frame.slot_1c = gen_data_004888dc;
  FUN_003f7644(object, gen_str_004a123c, &frame.slot_20);
  GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_004888d0));
  frame.slot_24 = gen_data_004888d4;
  FUN_003f7644(object, gen_str_004a124c, &frame.slot_28);
  GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_004888c8));
  frame.slot_2c = gen_data_004888cc;
  FUN_003f913c(object, gen_str_004a125c, &frame.slot_30);
  GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_004888c0));
  frame.slot_34 = gen_data_004888c4;
  FUN_003f913c(object, gen_str_004a126c, &frame.slot_38);
  FUN_00383108(object, gen_str_004a127c, gt_u32_from_ptr((const void *)gen_func_001a75d8));
  FUN_00383108(object, gen_str_004a1284, gt_u32_from_ptr((const void *)gen_func_001aaf20));
  FUN_00383108(object, gen_str_004a128c, gt_u32_from_ptr((const void *)gen_func_001aacec));
  FUN_00383108(object, gen_str_004a1298, gt_u32_from_ptr((const void *)gen_func_001aabe4));
  FUN_00383108(object, gen_arru8_004a12a8, gt_u32_from_ptr((const void *)gen_func_001a490c));
  FUN_00383108(object, gen_arru8_004a12b0, gt_u32_from_ptr((const void *)gen_func_001a490c));
  FUN_00383108(object, gen_str_004a12b8, gt_u32_from_ptr((const void *)gen_func_001a754c));
  FUN_00383108(object, gen_str_004a12c4, gt_u32_from_ptr((const void *)gen_func_001a74f4));
  FUN_00383108(object, gen_str_004a12d8, gt_u32_from_ptr((const void *)gen_func_001a749c));
  FUN_00383108(object, gen_str_004a12ec, gt_u32_from_ptr((const void *)gen_func_001a7444));
  FUN_00383108(object, gen_str_004a12fc, gt_u32_from_ptr((const void *)gen_func_001a73ec));
  FUN_00383108(object, gen_str_004a130c, gt_u32_from_ptr((const void *)gen_func_001ab064));
  FUN_00383108(object, gen_str_004a1318, gt_u32_from_ptr((const void *)gen_func_001ab1cc));
  frame.slot_40 = gen_data_004888b8;
  frame.slot_3c = gen_data_004888bc;
  FUN_003f8c68(object, gen_str_004a1324, &frame.slot_40);
  frame.slot_44 = gen_data_004888b4;
  frame.slot_48 = gen_data_004888b0;
  FUN_003f8c68(object, gen_str_004a1334, &frame.slot_48);
  FUN_00383108(object, gen_str_004a1344, gt_u32_from_ptr((const void *)gen_func_001aab0c));
  FUN_00383108(object, gen_str_004a1350, gt_u32_from_ptr((const void *)gen_func_001a9804));
  FUN_7570_0038951c(object, gen_str_004a1364, gt_u32_from_ptr((const void *)gen_func_001a9804), 0);
  FUN_00383108(object, gen_str_004a136c, gt_u32_from_ptr((const void *)gen_func_001aa690));
  FUN_00383108(object, gen_str_004a1378, gt_u32_from_ptr((const void *)gen_func_001aa57c));
  FUN_00383108(object, gen_str_004a1388, gt_u32_from_ptr((const void *)gen_func_001a988c));
  FUN_00383108(object, gen_str_004a1398, gt_u32_from_ptr((const void *)gen_func_001a73b0));
  FUN_00383108(object, gen_str_004a13a8, gt_u32_from_ptr((const void *)gen_func_001a99fc));
  FUN_00383108(object, gen_str_004a13bc, gt_u32_from_ptr((const void *)gen_func_001a9a98));
  FUN_00383108(object, gen_str_004a13d0, gt_u32_from_ptr((const void *)gen_func_001a7a7c));
  GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_004888a8));
  frame.slot_4c = gen_data_004888ac;
  GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_004888a0));
  frame.slot_54 = gen_data_004888a4;
  FUN_003f706c(object, gen_str_004a13e8, &frame.slot_50, &frame.slot_58);
  GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_00488898));
  frame.slot_5c = gen_data_0048889c;
  GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_00488890));
  frame.slot_64 = gen_data_00488894;
  FUN_003f74e0(object, gen_str_004a13f0, &frame.slot_60, &frame.slot_68);
  FUN_7570_003838e8(object, gen_str_004a13fc, gt_u32_from_ptr((const void *)gen_func_001a9b38), gt_u32_from_ptr((const void *)gen_func_001a9b38));
  GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_00488888));
  frame.slot_6c = gen_data_0048888c;
  GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_00488880));
  frame.slot_74 = gen_data_00488884;
  FUN_003f706c(object, gen_str_004a1404, &frame.slot_70, &frame.slot_78);
  FUN_7570_003838e8(object, gen_str_004a140c, gt_u32_from_ptr((const void *)gen_func_001a9c30), gt_u32_from_ptr((const void *)gen_func_001a9c30));
  FUN_003838e8(object, gen_str_004a141c, gen_code_001a4918, gen_code_001a4918);
  FUN_7570_003838e8(object, gen_str_004a1428, gt_u32_from_ptr((const void *)gen_func_001a9d40), gt_u32_from_ptr((const void *)gen_func_001a9d40));
  GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_00488878));
  frame.slot_7c = gen_data_0048887c;
  GT_STORE_P(frame.slot_88 , (u8 *) GT_LOAD_P(void, gen_ptr_00488870));
  frame.slot_84 = gen_data_00488874;
  FUN_003f7364(object, gen_str_004a1440, &frame.slot_80, &frame.slot_88);
  GT_STORE_P(frame.slot_90 , (u8 *) GT_LOAD_P(void, gen_ptr_00488868));
  frame.slot_8c = gen_data_0048886c;
  GT_STORE_P(frame.slot_98 , (u8 *) GT_LOAD_P(void, gen_ptr_00488860));
  frame.slot_94 = gen_data_00488864;
  FUN_003f71e8(object, gen_str_004a1448, &frame.slot_90, &frame.slot_98);
  frame.slot_a4 = gen_data_00488854;
  GT_STORE_P(frame.slot_a0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488858));
  frame.slot_9c = gen_data_0048885c;
  GT_STORE_P(frame.slot_a8 , (u8 *) GT_LOAD_P(void, gen_ptr_00488850));
  FUN_003f706c(object, gen_str_004a1450, &frame.slot_a0, &frame.slot_a8);
  FUN_7570_003838e8(object, gen_str_004a1460, gt_u32_from_ptr((const void *)gen_func_001a9e38), gt_u32_from_ptr((const void *)gen_func_001a9e38));
  FUN_7570_003838e8(object, gen_str_004a1474, gt_u32_from_ptr((const void *)gen_func_001ac4fc), gt_u32_from_ptr((const void *)gen_func_001ac4fc));
  FUN_003eabb4(object, gen_str_004a1480, 0, gt_u32_from_ptr((const void *)gen_func_001a79fc));
  FUN_003eabb4(object, gen_str_004a1490, 0, gt_u32_from_ptr((const void *)gen_func_001abf8c));
  FUN_7570_0038951c(object, gen_str_004a14a0, gt_u32_from_ptr((const void *)gen_func_001a9f28), 0);
  FUN_00383108(object, gen_str_004a14ac, gt_u32_from_ptr((const void *)gen_func_001a9f70));
  GT_STORE_P(frame.slot_b0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488848));
  frame.slot_ac = gen_data_0048884c;
  FUN_003f8fa0(object, gen_str_004a14c0, &frame.slot_b0);
  GT_STORE_P(frame.slot_b8 , (u8 *) GT_LOAD_P(void, gen_ptr_00488840));
  frame.slot_b4 = gen_data_00488844;
  GT_STORE_P(frame.slot_c0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488838));
  frame.slot_bc = gen_data_0048883c;
  FUN_003f706c(object, gen_str_004a14d4, &frame.slot_b8, &frame.slot_c0);
  frame.slot_cc = gen_data_0048882c;
  GT_STORE_P(frame.slot_c8 , (u8 *) GT_LOAD_P(void, gen_ptr_00488830));
  frame.slot_c4 = gen_data_00488834;
  GT_STORE_P(frame.slot_d0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488828));
  FUN_003f706c(object, gen_str_004a14e4, &frame.slot_c8, &frame.slot_d0);
  GT_STORE_P(frame.slot_d8 , (u8 *) GT_LOAD_P(void, gen_ptr_00488820));
  frame.slot_d4 = gen_data_00488824;
  FUN_003f8e04(object, gen_str_004a14f4, &frame.slot_d8);
  GT_STORE_P(frame.slot_e0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488818));
  frame.slot_dc = gen_data_0048881c;
  FUN_b23f_003f8c68(object, gen_str_004a1504, &frame.slot_e0);
  GT_STORE_P(frame.slot_e8 , (u8 *) GT_LOAD_P(void, gen_ptr_00488810));
  frame.slot_e4 = gen_data_00488814;
  FUN_b23f_003f8c68(object, gen_str_004a151c, &frame.slot_e8);
  GT_STORE_P(frame.slot_f0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488808));
  frame.slot_ec = gen_data_0048880c;
  FUN_b23f_003f8c68(object, gen_str_004a1534, &frame.slot_f0);
  GT_STORE_P(frame.slot_f8 , (u8 *) GT_LOAD_P(void, gen_ptr_00488800));
  frame.slot_f4 = gen_data_00488804;
  FUN_b23f_003f8c68(object, gen_str_004a154c, &frame.slot_f8);
  return FUN_00383108(object, gen_str_004a1564, gt_u32_from_ptr((const void *)gen_func_001a8020));
}
