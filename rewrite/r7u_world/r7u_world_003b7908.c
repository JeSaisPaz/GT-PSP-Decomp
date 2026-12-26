/* GT PSP EBOOT 0x003b7908 - leaf helper */
#include "r7u_world.h"

void *r7u_world_003b7908(R7uObj_003b7908_value *value, void *value2, void *value3)
{
  s32 tmp;
  u8 buf[16];
  tmp = GT_LOAD_P(void, value->f_4) - value3;
  r7u_callee_00375bac(value2, value3, tmp);
  r7u_callee_003b78f8(tmp + value2, GT_LOAD_P(void, value->f_4), buf);
  GT_STORE_P(value->f_4 , GT_LOAD_P(void, value->f_4) - ((value3 - value2) & 0xfffffffcU));
  return value2;
}
