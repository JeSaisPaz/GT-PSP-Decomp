/* GT PSP EBOOT 0x003d1870 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d1870(Arg0Object_de3163 *object, Arg1Object_f8d5ea *object2)
{
  Frame_003d1870 frame;
  LocalView_p2r9g_b15_00_003d1870_tmp *object_ptr;
  u8 *object_bytes = (u8 *) object;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1488);
  object->u32_4 = object2->u32_0;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d1870_tmp, object2->ptr_4);
  GT_STORE_P(object->ptr_8 , (void *) object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  object->u32_c = object2->u32_8;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d1870_tmp, object2->ptr_c);
  GT_STORE_P(object->ptr_10 , (void *) object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  object->u32_14 = 0;
  object->u32_18 = 0;
  FUN_001059f4(&frame.slot_3c, 0);
  frame.slot_8c = frame.slot_3c;
  frame.slot_88 = frame.slot_38;
  frame.slot_80 = frame.slot_30;
  frame.slot_84 = frame.slot_34;
  frame.slot_7c = frame.slot_2c;
  FUN_003cff30(((void *) object) + 0x1c, 0, 0xffffffff, &frame.slot_c9, &frame.slot_8c, 0);
  FUN_003cf650(((void *) object) + 0x48, 0, 0xffffffff, &frame.slot_ca, 0xffffffff, 0);
  FUN_003cf650(((void *) object) + 0x64, 0, 0xffffffff, &frame.slot_cb, 0xffffffff, 0);
  FUN_003cf650(((void *) object) + 0x80, 0, 0xffffffff, &frame.slot_cc, 0xffffffff, 0);
  FUN_001059f4(&frame.slot_50, 0);
  frame.slot_a0 = frame.slot_50;
  frame.slot_9c = frame.slot_4c;
  frame.slot_98 = frame.slot_48;
  frame.slot_94 = frame.slot_44;
  frame.slot_90 = frame.slot_40;
  FUN_003cff30(((void *) object) + 0x9c, 0, 0xffffffff, &frame.slot_cd, &frame.slot_a0, 0);
  FUN_003cf650(((void *) object) + 0xc8, 0, 0xffffffff, &frame.slot_ce, 0xffffffff, 0);
  FUN_001059f4(&frame.slot_64, 0);
  frame.slot_b4 = frame.slot_64;
  frame.slot_b0 = frame.slot_60;
  frame.slot_ac = frame.slot_5c;
  frame.slot_a8 = frame.slot_58;
  frame.slot_a4 = frame.slot_54;
  FUN_003cff30((Arg0Object_de3163 *) (object_bytes + 228), 0, 0xffffffff, &frame.slot_cf, &frame.slot_b4, 0);
  FUN_001059f4(&frame.slot_78, 0);
  frame.slot_c8 = frame.slot_78;
  frame.slot_c4 = frame.slot_74;
  frame.slot_c0 = frame.slot_70;
  frame.slot_bc = frame.slot_6c;
  frame.slot_b8 = frame.slot_68;
  FUN_003cff30((Arg0Object_de3163 *) (object_bytes + 272), 0, 0xffffffff, &frame.slot_d0, &frame.slot_c8, 0);
  object->u8_158 = 0;
  object->u32_13c = 0;
  object->u32_140 = 0;
  object->u32_144 = 0;
  object->u32_148 = 0;
  object->u32_14c = 0;
  object->u32_150 = 0;
  object->u32_154 = 0;
  return;
}
