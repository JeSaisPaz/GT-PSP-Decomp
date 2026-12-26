/* GT PSP EBOOT 0x004706f0 - leaf helper */
#include "r8u_t27.h"

u8 *r8u_t27_004706f0(s32 value, s32 value2_word)
{
  s8 value2 = (s8) value2_word;
  u8 word;
  GenObj_t27_004706f0_ptr *entry;
  u8 *handle;
  if (value == 0)
  {
    return (u8 *) gen_arrs32_005734a4;
  }
  entry = (GenObj_t27_004706f0_ptr *) gen_callee2_00470398((u32) value, 0);
  handle = entry->f_c;
  if (value == 1)
  {
    entry->f_c[0] = (u8) value2;
  }
  else
  {
    gen_callee_00332018(handle, (u32) value2, (u32) value);
  }
  word = gen_u8_004d7e28;
  entry->f_0 = value;
  entry->f_8 = 0;
  handle[value] = word;
  return handle;
}
