/* GT PSP EBOOT 0x0020bec8 - leaf helper */
#include "p2_b08_00.h"
u32 fn_str_oneffectend_0020bec8(Arg0Object_2a5c34 *object, s32 value2)
{
  Frame_0020bec8 frame;
  u32 word;
  if ((object->s32_60 & 4U) != 0)
  {
    FUN_00265b3c(frame.slot_24, gen_str_004a576c);
    FUN_00277fd0(object, ((void *) object) + 0x64, frame.slot_24);
    FUN_00265d68(frame.slot_24);
    FUN_00265b3c(frame.slot_28, gen_str_004a577c);
    FUN_00277fd0(object, ((void *) object) + 0x68, frame.slot_28);
    FUN_00265d68(frame.slot_28);
    FUN_00265b3c(frame.slot_2c, gen_str_004a5788);
    FUN_00277fd0(object, ((void *) object) + 0x6c, frame.slot_2c);
    FUN_00265d68(frame.slot_2c);
    FUN_00265b3c(frame.slot_30, gen_str_004a5798);
    FUN_00277fd0(object, ((void *) object) + 0x70, frame.slot_30);
    FUN_00265d68(frame.slot_30);
  }
  if (value2 != 0)
  {
    FUN_00257a08(value2);
  }
  if (object->s32_74 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_74));
  }
  word = object->s32_60;
  object->s32_74 = value2;
  object->s32_60 = ((word & 0xfff3ffff) | (((word & 0x3ffff) >> 0x11) << 0x13)) | (((word & 0x1ffff) >> 0x10) << 0x12);
  return GT_LOAD_FN(Vcall_0020bec8_1, GT_LOAD_P(Vtable_0020bec8_object, object->ptr_0)->ptr_198)(object);
}
