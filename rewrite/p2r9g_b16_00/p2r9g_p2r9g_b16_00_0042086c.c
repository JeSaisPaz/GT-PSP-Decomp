/* GT PSP EBOOT 0x0042086c - leaf helper */
#include "p2r9g_b16_00.h"
void p2r9g_p2r9g_b16_00_0042086c(u32 *object, u32 value2, u32 value3, u32 value4)
{
  void *aux_ptr;
  aux_ptr = (void *) fn_str_basic_string_s_construct_nul_00381e00(value2, value3, value4);
  *object = (u32) ((__UINTPTR_TYPE__) aux_ptr);
  return;
}
