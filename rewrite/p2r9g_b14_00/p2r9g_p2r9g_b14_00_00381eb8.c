/* GT PSP EBOOT 0x00381eb8 - leaf helper */
#include "p2r9g_b14_00.h"
void *p2r9g_p2r9g_b14_00_00381eb8(u32 *object, s32 value2, u32 value3)
{
  void *aux_ptr;
  s32 offset;
  offset = -1;
  if (value2 != 0)
  {
    offset = FUN_00331f60(value2, 0xffffffff);
    offset = value2 + offset;
  }
  aux_ptr = (void *) fn_str_basic_string_s_construct_nul_910b_00381e00(value2, offset, value3, value2);
  *object = (u32) ((__UINTPTR_TYPE__) aux_ptr);
  return aux_ptr;
}
