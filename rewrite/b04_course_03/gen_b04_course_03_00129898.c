/* GT PSP EBOOT 0x00129898 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00129898(Arg0Object_9f354a *value, Arg1Object_b6553d *value2, Arg2Object_ec1f36 *value3)
{
  u8 state;
  u8 result;
  u8 call_result;
  u8 out_value;
  u8 status_value;
  u8 op_result;
  value2->u8_92 = value3->u8_39;
  value2->u8_93 = value3->u8_3a;
  value2->u8_94 = value3->u8_3d;
  value2->u8_95 = value3->u8_3e;
  value2->u8_5a = value3->u8_48;
  value2->u8_72 = value3->u8_49;
  value2->u8_1d0 = value3->u8_23;
  value2->u8_1d1 = value3->u8_24;
  value2->u8_1d2 = value3->u8_25;
  value2->u8_1d3 = value3->u8_26;
  value2->u8_1d8 = value3->u8_27;
  value2->u8_1d9 = value3->u8_28;
  value2->u8_1da = value3->u8_29;
  value2->u8_1db = value3->u8_2a;
  value2->u8_1d4 = value3->u8_2b;
  value2->u8_1d5 = value3->u8_2c;
  value2->u8_1d6 = value3->u8_2d;
  value2->u8_1d7 = value3->u8_2e;
  value2->u8_1dc = value3->u8_2f;
  value2->u8_1dd = value3->u8_30;
  value2->u8_1de = value3->u8_31;
  value2->u8_1df = value3->u8_32;
  value2->u8_90 = value3->u8_21;
  value2->u8_91 = value3->u8_22;
  value2->u8_5b = value3->u8_70;
  value2->u8_73 = value3->u8_71;
  value2->u8_5c = value3->u8_4c;
  value2->u8_5e = value3->u8_4e;
  value2->u8_60 = value3->u8_50;
  value2->u8_62 = value3->u8_52;
  value2->u8_74 = value3->u8_4d;
  value2->u8_76 = value3->u8_4f;
  value2->u8_78 = value3->u8_51;
  value2->u8_7a = value3->u8_53;
  value2->u16_66 = (u16) value3->u8_3b;
  value2->u16_7e = (u16) value3->u8_3c;
  value2->u8_65 = value3->u8_4a;
  value2->u8_7d = value3->u8_4b;
  value2->u8_88 = value->u8_131;
  value2->u8_89 = value->u8_132;
  value2->u8_8e = value->u8_138;
  value2->u8_8f = value->u8_139;
  value2->u8_8c = value->u8_13c;
  value2->u8_8d = value->u8_13d;
  call_result = value3->u8_54;
  result = FUN_fe32_0012e4f8(value, value3->u8_55, value3->u8_56, call_result, value->u8_13e);
  value2->u8_5d = result;
  call_result = FUN_fe32_0012e4f8(value, value3->u8_58, value3->u8_59, call_result, value->u8_13f);
  value2->u8_5f = call_result;
  call_result = value3->u8_5b;
  out_value = FUN_fe32_0012e4f8(value, value3->u8_5c, value3->u8_5d, call_result, value->u8_13e);
  value2->u8_61 = out_value;
  call_result = FUN_fe32_0012e4f8(value, value3->u8_5f, value3->u8_60, call_result, value->u8_13f);
  value2->u8_63 = call_result;
  call_result = value3->u8_62;
  status_value = FUN_fe32_0012e4f8(value, value3->u8_63, value3->u8_64, call_result, value->u8_142);
  value2->u8_75 = status_value;
  call_result = FUN_fe32_0012e4f8(value, value3->u8_66, value3->u8_67, call_result, value->u8_143);
  value2->u8_77 = call_result;
  call_result = value3->u8_69;
  op_result = FUN_fe32_0012e4f8(value, value3->u8_6a, value3->u8_6b, call_result, value->u8_144);
  value2->u8_79 = op_result;
  call_result = FUN_fe32_0012e4f8(value, value3->u8_6d, value3->u8_6e, call_result, value->u8_145);
  value2->u8_7b = call_result;
  call_result = FUN_e8df_0012e4f8(value, value3->u8_73, value3->u8_74, value3->u8_72, value->u8_146);
  value2->u8_59 = call_result;
  call_result = FUN_e8df_0012e4f8(value, value3->u8_77, value3->u8_78, value3->u8_76, value->u8_147);
  value2->u8_71 = call_result;
  value2->u8_a8 = value3->u8_7a;
  if (value3->u8_7d == '\0')
  {
    value2->u16_9a = value->u16_134;
    value2->u16_9c = value->u16_136;
    state = value3->u8_7b;
  }
  else
  {
    state = value3->u8_7b;
  }
  if (state == '\0')
  {
    value2->u16_68 = (u16) value->u8_13a;
    value2->u16_80 = (u16) value->u8_13b;
    call_result = value3->u8_90;
  }
  else
  {
    call_result = value3->u8_90;
  }
  value2->u8_29 = call_result;
  value2->u16_6a = value->u16_164;
  value2->u16_82 = value->u16_166;
  return;
}
