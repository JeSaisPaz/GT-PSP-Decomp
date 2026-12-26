/* GT PSP EBOOT 0x00470398 - leaf helper */
#include "r8u_t27.h"

void *fn_str_basic_string_s_create_00470398(u32 value, u32 value2)
{
  u32 end;
  u32 alloc;
  GenObj_t27_00470398_tmp *entry;
  if (0x3ffffffcU < value)
  {
    gen_callee2_00356ddc(gen_str_004b185c);
    gen_callee_00371710();
  }
  if (value2 < value)
  {
    if (value < (value2 << 1))
    {
      value = value2 << 1;
    }
    end = value + 0x1d;
    alloc = value + 0xd;
    if (end < 0x1001U)
      goto label_1;
  }
  else
  {
    end = value + 0x1d;
    alloc = value + 0xd;
    if (end < 0x1001U)
      goto label_1;
  }
  if (value2 < value)
  {
    value = value + (0x1000U - (end & 0xfffU));
    alloc = value + 0xd;
    if (0x3ffffffcU < value)
    {
      value = 0x3ffffffcU;
      alloc = 0x40000009U;
    }
  }
  label_1:
  entry = (GenObj_t27_00470398_tmp *) gen_callee_0035e344(alloc);
  entry->f_4 = value;
  return entry;
}
