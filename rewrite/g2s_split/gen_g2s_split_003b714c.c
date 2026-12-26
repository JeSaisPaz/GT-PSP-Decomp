/* GT PSP EBOOT 0x003b714c - leaf helper */
#include "g2s_split.h"
s32 gen_g2s_split_003b714c(Arg0Object_36c3f8 *value)
{
  value = (Arg0Object_36c3f8 *) (((u8 *) (((void *) value) + (value->s32_48 * 0xc))) + 0x10);
  return (value->s32_10 - value->s32_c) >> 5;
}
