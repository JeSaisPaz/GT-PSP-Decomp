/* GT PSP EBOOT 0x003fcad4 - leaf helper */
#include "p2r9g_b15_00.h"
void *p2r9g_p2r9g_b15_00_003fcad4(u32 *object, s32 value2, s32 value3, u32 value4)
{
  void *aux_ptr;
  aux_ptr = (void *) fn_str_basic_string_s_construct_nul_00381e00(value2, value3 + value2, value4);
  *object = (u32) ((__UINTPTR_TYPE__) aux_ptr);
  return aux_ptr;
}
