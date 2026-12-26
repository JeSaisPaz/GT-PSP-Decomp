/* GT PSP EBOOT 0x002c88f0 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_002c88f0(Arg0Object_8e1799 *value)
{
  u32 word;
  FUN_00330888(((void *) value) + 0x60);
  word = value->u32_94;
  FUN_00330b24(((void *) value) + 0x60);
  return word;
}
