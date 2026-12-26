/* GT PSP EBOOT 0x00353edc - leaf helper */
#include "gen_bulk2_33_e.h"

u32 gen_33_e_00353edc(u32 value, u32 value2, u32 value3, u32 value4)
{
  if (((s32) value4) < 0)
  {
    value4 = 0;
  }
  if (((s32) value3) < 0)
  {
    value3 = 0;
  }
  if (((s32) value) < 0)
  {
    value = 0;
  }
  if (((s32) value2) < 0)
  {
    value2 = 0;
  }
  return (((((value3 >> 0x17) & 0xffff00ff) | (((value4 >> 0x17) & 0xff) << 8)) << 0x10) | ((value >> 0x17) & 0xffff00ff)) | (((value2 >> 0x17) & 0xff) << 8);
}
