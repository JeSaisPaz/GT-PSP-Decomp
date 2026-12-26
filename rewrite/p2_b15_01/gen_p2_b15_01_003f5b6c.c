/* GT PSP EBOOT 0x003f5b6c - leaf helper */
#include "p2_b15_01.h"
void *gen_p2_b15_01_003f5b6c(Arg0Object_1422df *value, void *value2, void *value3)
{
  u8 *value2_bytes = (u8 *) value2;
  u8 *value3_bytes = (u8 *) value3;
  Frame_003f5b6c frame;
  s32 offset;
  offset = GT_LOAD_P(u8, value->ptr_4) - value3_bytes;
  FUN_32b2_00375bac(value2, value3, offset);
  FUN_003f51d8((void *) (value2_bytes + offset), GT_LOAD_P(u8, value->ptr_4), frame.slot_30);
  GT_STORE_P(value->ptr_4 , GT_LOAD_P(u8, value->ptr_4) - ((value3_bytes - value2_bytes) & 0xfffffffcU));
  return value2;
}
