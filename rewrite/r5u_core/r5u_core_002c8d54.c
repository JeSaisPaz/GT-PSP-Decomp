/* GT PSP EBOOT 0x002c8d54 - leaf helper */
#include "r5u_core.h"

s32 r5u_core_002c8d54(u32 value, R5uObj_002c8d54_value2 *value2, u32 value3, u32 *object4)
{
  (void) value;
  return sceMpegAtracDecode(value2->f_b0, value2->f_b8, value3, *object4);
}
