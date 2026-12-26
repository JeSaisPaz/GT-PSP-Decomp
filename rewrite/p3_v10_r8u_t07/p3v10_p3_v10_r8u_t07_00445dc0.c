/* GT PSP EBOOT 0x00445dc0 - leaf helper */
#include "p3_v10_r8u_t07.h"
void *p3v10_p3_v10_r8u_t07_00445dc0(Arg0Object_1422df *value, void *value2, void *value3)
{
  u8 *value2_bytes = (u8 *) value2;
  u8 *value3_bytes = (u8 *) value3;
  Frame_00445dc0 frame;
  s32 offset;
  offset = GT_LOAD_P(u8, value->ptr_4) - value3_bytes;
  FUN_00375bac(value2, value3, offset);
  FUN_00442fd4((void *) (value2_bytes + offset), GT_LOAD_P(u8, value->ptr_4), frame.slot_30);
  GT_STORE_P(value->ptr_4 , GT_LOAD_P(u8, value->ptr_4) - ((value3_bytes - value2_bytes) & 0xfffffffcU));
  return value2;
}
