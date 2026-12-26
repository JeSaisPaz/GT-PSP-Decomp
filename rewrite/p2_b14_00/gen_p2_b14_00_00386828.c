/* GT PSP EBOOT 0x00386828 - leaf helper */
#include "p2_b14_00.h"
void *gen_p2_b14_00_00386828(Arg0Object_1422df *value, void *value2, void *value3)
{
  u8 *value2_bytes = (u8 *) value2;
  u8 *value3_bytes = (u8 *) value3;
  Frame_00386828 frame;
  s32 offset;
  offset = GT_LOAD_P(u8, value->ptr_4) - value3_bytes;
  FUN_32b2_00375bac(value2, value3, offset);
  FUN_003867c0((void *) (value2_bytes + offset), GT_LOAD_P(u8, value->ptr_4), frame.slot_30);
  GT_STORE_P(value->ptr_4 , GT_LOAD_P(u8, value->ptr_4) - ((value3_bytes - value2_bytes) & 0xfffffffeU));
  return value2;
}
