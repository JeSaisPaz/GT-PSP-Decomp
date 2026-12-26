/* GT PSP EBOOT 0x000d1afc - leaf helper */
#include "p3_alclean_03.h"
void p3al_p3_alclean_03_000d1afc(Arg0Object_9f7665 *object)
{
  LocalView_p3_alclean_03_000d1afc_ptr *object_ptr;
  u16 *aux_ptr;
  LocalView_p3_alclean_03_000d1afc_ptr3 *item_ptr;
  s32 offset;
  object = GT_LOAD_P(void, object->voidptr_0);
  object->u32_0 = 0x66000000;
  offset = 0;
  object->u16_c = 0x100;
  object->u16_e = 0;
  object_ptr = ((void *) object) + 0x40;
  object->u32_10 = 0x70170000;
  object->u32_14 = 0xb80b0000;
  object->u16_1a = 0x400;
  object->u32_1c = 0;
  object->u32_2c = 0xffffffff;
  object->u16_34 = 0xe803;
  object->u16_4 = 0;
  object->u16_6 = 0;
  object->u16_8 = 0;
  object->u16_a = 0;
  object->u16_36 = 0x400;
  object->u16_18 = 0x400;
  object->u32_20 = 0xffffffff;
  object->u32_28 = 0xffffffff;
  object->u16_30 = 0xe803;
  object->u16_32 = 0xe803;
  object->u32_38 = 0;
  object->u32_3c = 0;
  item_ptr = (void *) object;
  do
  {
    offset = offset + 1;
    object_ptr->u16_0 = 0xffff;
    object_ptr = (LocalView_p3_alclean_03_000d1afc_ptr *) (((u8 *) object_ptr) + 2);
    item_ptr->u8_58 = 0;
    item_ptr = (LocalView_p3_alclean_03_000d1afc_ptr3 *) (((u8 *) item_ptr) + 1);
  }
  while (offset != 4);
  object->u8_4b = 1;
  offset = 0;
  object->u8_25 = 0xff;
  object->u8_48 = 0;
  aux_ptr = (u16 *) (((u8 *) object) + 0x66);
  object->u8_49 = 1;
  object->u8_4a = 0;
  object->u8_4c = 0;
  object->u8_4d = 0;
  object->u8_24 = 0;
  object->u8_26 = 0;
  object->u8_27 = 0;
  object->u8_4e = 0;
  object->u8_4f = 0;
  object->u8_50 = 0;
  object->u8_51 = 0;
  object->u8_52 = 0;
  object->u8_53 = 0;
  object->u8_54 = 0;
  object->u8_55 = 0;
  object->u8_56 = 0;
  object->u8_57 = 0;
  object->u8_60 = 0;
  item_ptr = (void *) object;
  do
  {
    offset = offset + 1;
    item_ptr->u8_61 = 0;
    item_ptr = (LocalView_p3_alclean_03_000d1afc_ptr3 *) (((u8 *) item_ptr) + 1);
    *aux_ptr = 0xffff;
    aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
  }
  while (offset != 4);
  object->u8_71 = 0xff;
  offset = 0;
  object->u8_6e = 0;
  aux_ptr = (u16 *) (((u8 *) object) + 0x7a);
  object->u8_6f = 0;
  object->u8_70 = 0;
  object->u8_72 = 0;
  object->u8_73 = 0;
  object->u8_74 = 0;
  object->u8_75 = 0;
  object->u8_76 = 0;
  object->u8_77 = 0;
  object->u8_78 = 0;
  object->u8_79 = 0;
  do
  {
    offset = offset + 1;
    *aux_ptr = 0xffff;
    aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
  }
  while (offset != 4);
  thunk_FUN_27f7_000eb448(((u8 *) object) + 0x82);
  return;
}
