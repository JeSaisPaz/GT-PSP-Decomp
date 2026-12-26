/* GT PSP EBOOT 0x0047106c - leaf helper */
#include "g2s_split.h"
void *fn_str_basic_string_m_replace_aux_0047106c(s32 *object, s32 value2, s32 value3, u32 value4, s8 value5)
{
  return fn_str_basic_string_m_replace_aux_00470fac(object, value2 - (*object), value3 - value2, value4, (s32) value5);
}
