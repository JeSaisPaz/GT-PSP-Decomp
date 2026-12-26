/* GT PSP EBOOT 0x0032e09c - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0032e09c(Arg0Object_1db263 *value, Arg1Object_170307 *object2)
{
  Frame_0032e09c frame;
  u16 word;
  u32 result;
  frame.slot_2c = object2->u32_0;
  frame.slot_28 = 0;
  frame.slot_24 = 0;
  frame.slot_20 = 0;
  frame.slot_1c = 0;
  frame.slot_18 = 0;
  frame.slot_30 = 0;
  FUN_00378830(&frame.slot_28, ((void *) object2) + 4, 8);
  word = (u16) (((const u8 *) object2)[0x10] | (((const u8 *) object2)[0x11] << 8));
  frame.slot_20 = object2->u32_c;
  value->u32_8 = 0;
  frame.slot_1c = (((u32) ((u16) ((((u32) frame.slot_1c) >> 16) & 65535))) << 16) | ((u16) word);
  frame.slot_18 = 0;
  result = sceNetAdhocctlJoin_00476ee0(&frame.slot_30);
  return (result >> 0x1f) ^ 1;
}
