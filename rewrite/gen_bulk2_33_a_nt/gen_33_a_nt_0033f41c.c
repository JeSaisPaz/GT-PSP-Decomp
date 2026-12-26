/* GT PSP EBOOT 0x0033f41c - leaf helper */
#include "gen_bulk2_33_a_nt.h"

void gen_33_a_nt_0033f41c(void *value, u32 value2, u32 value3, GenObj_33_a_nt_arg3_a71da9 *value4, s32 value5, u32 value6, u32 value7, u32 value8)
{
  u16 *handle;
  u8 *base = (u8 *) value;
  s16 *slot;
  (void) value3;
  (void) value6;
  if ((value5 == 0xc) && (value4->f_8_u16 < 0x20) && ((-1) < value4->f_a))
  {
    handle = gen_callee2_0033b098((void *)(base + 0x8dc), value2, value7, value8);
    slot = (void *)(base + (value4->f_8_u16 * 2) + 0x948);
    if (handle != 0 && (((u32) (*handle)) == ((u32) ((s32) (*slot)))))
    {
      gen_callee2_0033cb48(value, (s32) ((s16) value4->f_8_u16), 0);
      gen_callee_0033f370(value, (s32) value4->f_8, (s32) value4->f_a);
      return;
    }
  }
  return;
}
