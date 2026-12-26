/* GT PSP EBOOT 0x0020e944 - leaf helper */
#include "p2r2_b08_00.h"
u64 gen_p2r2_b08_00_0020e944(Arg0Object_0691be *value)
{
  s64 word;
  word = ((u64) value->u32_c) * 1000000;
  return FUN_0036b518((s32) word, (s32) (((u64) word) >> 0x20), value->u32_10, 0);
}
