/* GT PSP EBOOT 0x0032b468 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0032b468(Arg0Object_c64950 *value)
{
  value->u8_6 = 1;
  value->u32_12a8 = 0xffffffff;
  value->u32_c = 0xffffffff;
  value->u32_a0 = 0;
  value->u32_a4 = 0;
  value->u32_a8 = 0;
  value->u32_ac = 0;
  value->u32_12b0 = 0;
  value->u32_12b4 = 0;
  value->u8_5 = 0;
  value->u8_7 = 0;
  value->u8_8 = 0;
  value->u32_10 = 0;
  value->u32_8f8 = 0;
  FUN_00332018(((void *) value) + 0x1c, 0, 0x80);
  FUN_00332018(((void *) value) + 0xb0, 0, 0x848);
  FUN_00332018(((void *) value) + 0x928, 0, 0x980);
  FUN_00332018(((void *) value) + 0x12b8, 0, 0x8300);
  FUN_00332018(((void *) value) + 0x95b8, 0, 0x80);
  FUN_0032b44c(value);
  value->u8_9648 = 0;
  value->u32_9640 = 0;
  value->u32_9644 = 0;
  return;
}
