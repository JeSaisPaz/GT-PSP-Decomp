/* GT PSP EBOOT 0x003263d0 - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_003263d0(s32 value, s32 value2, s32 value3)
{
  u8 word;
  word = *((u8 *) ((__INTPTR_TYPE__) (value + value2)));
  *((u8 *) ((__INTPTR_TYPE__) (value + value2))) = *((u8 *) ((__INTPTR_TYPE__) (value + value3)));
  *((u8 *) ((__INTPTR_TYPE__) (value + value3))) = word;
  return;
}
