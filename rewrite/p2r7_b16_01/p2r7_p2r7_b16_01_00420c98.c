/* GT PSP EBOOT 0x00420c98 - leaf helper */
#include "p2r7_b16_01.h"
void p2r7_p2r7_b16_01_00420c98(Arg0Object_a8dcaf *value, u32 value2, Arg2Object_682b06 *object3, u32 value4, u32 value5)
{
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *cursor;
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_00420c98_ptr_0) aux_ptr)(object3->s32_0 + delta, 0, 0, value4, value5);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  ((FnPtr_00420c98_ptr_1) aux_ptr)(cursor + offset, value2, value4, value5);
  return;
}
