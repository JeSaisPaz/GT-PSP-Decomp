/* GT PSP EBOOT 0x003fbafc - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003fbafc(u32 value, u32 value2, s32 value3, u32 value4, Arg4Object_f56df3 *object5)
{
  Frame_003fbafc frame;
  s32 state;
  s32 offset;
  u32 word;
  void *aux_ptr;
  (void) value;
  (void) value2;
  aux_ptr = (void *) GT_LOAD_P(void, object5->voidptr_0);
  word = object5->s32_4;
  if (0 < value3)
  {
    FUN_001bae4c(frame.slot_2c, gt_ptr_from_u32(value2));
    offset = ((s32) word) >> 1;
    if ((word & 1) != 0)
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) ((__INTPTR_TYPE__) (frame.slot_2c[0] + offset)))), aux_ptr));
    }
    FUN_00281940(&frame.slot_30, value4);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_arru8_004a1eac);
    }
    state = FUN_002815e8(frame.slot_30);
    ((FnPtr_003fbafc_ptr_0) aux_ptr)(frame.slot_2c[0] + offset, state != 0);
    FUN_4202_002579ec(&frame.slot_30);
    FUN_4202_002579ec(frame.slot_2c);
  }
  return;
}
