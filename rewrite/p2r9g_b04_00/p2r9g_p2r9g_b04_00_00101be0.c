/* GT PSP EBOOT 0x00101be0 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00101be0(Arg0Object_34a079 *object)
{
  s32 offset;
  s32 result;
  u8 *object_bytes = (u8 *) object;
  offset = object->s32_0;
  GT_STORE_P(object->ptr_0 , (void *) ((void *) object));
  result = ((s32) ((__INTPTR_TYPE__) object)) - offset;
  FUN_003cebd8(((void *) object) + 4, result);
  FUN_003cebd8(((void *) object) + 8, result);
  FUN_003cebd8(((void *) object) + 0xc, result);
  FUN_003cebd8(((void *) object) + 0x10, result);
  FUN_003cebd8(((void *) object) + 0x14, result);
  FUN_003cec68(((void *) object) + 0x18, result);
  FUN_003cebf0((Arg0Object_34a079 *) (object_bytes + 76), result);
  FUN_003cec94((Arg0Object_34a079 *) (object_bytes + 100), result);
  FUN_003cec94((Arg0Object_34a079 *) (object_bytes + 104), result);
  FUN_003cecb8((Arg0Object_34a079 *) (object_bytes + 88), result);
  FUN_003cec08((Arg0Object_34a079 *) (object_bytes + 64), result);
  FUN_003cecdc((Arg0Object_34a079 *) (object_bytes + 40), result);
  FUN_003cecdc((Arg0Object_34a079 *) (object_bytes + 44), result);
  FUN_003cecdc((Arg0Object_34a079 *) (object_bytes + 48), result);
  FUN_003cecdc((Arg0Object_34a079 *) (object_bytes + 52), result);
  FUN_003cecdc((Arg0Object_34a079 *) (object_bytes + 56), result);
  FUN_003cecdc((Arg0Object_34a079 *) (object_bytes + 60), result);
  FUN_003ced00((Arg0Object_34a079 *) (object_bytes + 116), result);
  FUN_003cebd8(((Arg0Object_34a079 *) ((void *) object + 0x78)), result);
  FUN_003cec20(((Arg0Object_34a079 *) ((void *) object + 0x7c)), result);
  FUN_003ced24(((Arg0Object_34a079 *) ((void *) object + 0x80)), result);
  FUN_003cec38(((Arg0Object_34a079 *) ((void *) object + 0x84)), result);
  return;
}
