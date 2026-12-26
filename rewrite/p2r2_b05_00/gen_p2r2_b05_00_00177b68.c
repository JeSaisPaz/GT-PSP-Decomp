/* GT PSP EBOOT 0x00177b68 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_00177b68(Arg0Object_b277f7 *value)
{
  u32 word;
  u32 result;
  u32 offset;
  u32 *aux_ptr;
  u32 *temp_ptr;
  u32 state;
  u32 call_result;
  value->u8_88 = 1;
  result = FUN_73c9_00173260(value);
  FUN_001ad7b8(result);
  call_result = FUN_001f9934();
  FUN_00177b18(value, call_result);
  FUN_0017451c(value);
  aux_ptr = GT_LOAD_P(void, value->voidptr_74);
  temp_ptr = GT_LOAD_P(void, value->voidptr_7c);
  offset = value->u32_78;
  state = value->u32_80;
  while (word = offset & 0x1f, (temp_ptr != aux_ptr) || (state != offset))
  {
    offset = offset + 1;
    *aux_ptr = (*aux_ptr) & (~(1 << word));
    if (offset == 0x20)
    {
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
      offset = 0;
    }
  }

  return;
}
