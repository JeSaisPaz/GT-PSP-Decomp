/* GT PSP EBOOT 0x004729d8 - leaf helper */
#include "g2m_b17.h"
void *fn_str_basic_string_basic_string_004729d8(u32 *object, s32 *object2, u32 value3, u32 value4, u32 value5)
{
  u32 state;
  void *aux_ptr;
  u8 *cursor;
  cursor = (u8 *) ((__INTPTR_TYPE__) (*object2));
  if ((*((u32 *) (cursor + (-0xc)))) < value3)
  {
    FUN_00356edc(gen_str_004b194c);
  }
  state = (*((u32 *) (cursor + (-0xc)))) - value3;
  if (state <= value4)
  {
    value4 = state;
  }
  aux_ptr = (void *) fn_str_basic_string_s_construct_nul_00472750(cursor + value3, (value3 + cursor) + (s32) value4, value5);
  *object = (u32) ((__UINTPTR_TYPE__) aux_ptr);
  return aux_ptr;
}
