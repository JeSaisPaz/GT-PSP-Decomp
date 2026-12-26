/* GT PSP EBOOT 0x00470ee4 - leaf helper */
#include "g2s_split.h"
void *gen_g2s_split_00470ee4(void *value, void *value2)
{
  u32 result;
  result = FUN_00331f60(value2);
  return fn_str_basic_string_assign_00470dd8(value, value2, result);
}
