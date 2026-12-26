/* GT PSP EBOOT 0x00406c4c - leaf helper */
#include "p2r9g_b16_00.h"
void p2r9g_p2r9g_b16_00_00406c4c(u32 value, u32 value2, s32 value3, u32 value4, Arg4Object_f56df3 *object5)
{
  Frame_00406c4c frame;
  s32 offset;
  u32 word;
  void *aux_ptr;
  float value_f;
  (void) value;
  (void) value2;
  aux_ptr = (void *) GT_LOAD_P(void, object5->voidptr_0);
  word = object5->s32_4;
  if (0 < value3)
  {
    FUN_001ea140(frame.slot_2c, value2);
    offset = ((s32) word) >> 1;
    if ((word & 1) != 0)
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) ((__INTPTR_TYPE__) (frame.slot_2c[0] + offset)))), aux_ptr));
    }
    FUN_00283cd8(&frame.slot_30, value4);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a3ec8);
    }
    value_f = FUN_00283824(frame.slot_30);
    ((FnPtr_00406c4c_ptr_0) aux_ptr)(value_f, frame.slot_2c[0] + offset);
    FUN_4202_002579ec(&frame.slot_30);
    FUN_4202_002579ec(frame.slot_2c);
  }
  return;
}
