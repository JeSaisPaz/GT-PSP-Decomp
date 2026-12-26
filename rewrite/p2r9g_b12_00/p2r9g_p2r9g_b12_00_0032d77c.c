/* GT PSP EBOOT 0x0032d77c - leaf helper */
#include "p2r9g_b12_00.h"
extern void p2r9g_p2r9g_b12_00_0032d600(void *object, u32 value2);
void p2r9g_p2r9g_b12_00_0032d77c(Arg0Object_69ab90 *value, u32 value2)
{
  s32 offset;
  u32 delta;
  u32 distance;
  u32 word;
  u32 state;
  LocalView_p2r9g_b12_00_0032d77c_ptr *object_ptr;
  void *cursor;
  void *aux_ptr;
  u64 result;
  if (value->s32_c < 0)
  {
    return;
  }
  cursor = ((void *) value) + 0x8fc;
  if (value->u8_8 != '\0')
  {
    value->u8_8 = 0;
    goto label_1;
  }
  FUN_003304e0(cursor);
  if ((value->u8_5 == '\0') && ((*((s32 *) (((u32) ((__UINTPTR_TYPE__) value)) + ((u8 *) ((__INTPTR_TYPE__) 0x12a8))))) < 0))
  {
    result = sceKernelGetSystemTimeWide_0032a05c();
    aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (((u64) result) >> 0x20)));
    if ((((s32) ((__INTPTR_TYPE__) aux_ptr)) <= (*((s32 *) (((u32) ((__UINTPTR_TYPE__) value)) + ((u8 *) ((__INTPTR_TYPE__) 0x12b4)))))) && (((GT_LOAD_P(void, *((GT_PTR32(void) *) (((u32) ((__UINTPTR_TYPE__) value)) + ((u8 *) ((__INTPTR_TYPE__) 0x12b4)))))) != aux_ptr) || (((u32) result) <= (*((u32 *) (((u32) ((__UINTPTR_TYPE__) value)) + ((u8 *) ((__INTPTR_TYPE__) 0x12b0))))))))
      goto label_2;
    FUN_0033057c(cursor);
  }
  else
  {
    label_2:
    FUN_73c9_0033057c(cursor);

    if (value->s8_9648 == '\0')
    {
      label_3:
      p2r9g_p2r9g_b12_00_0032d600(value, value2);
      return;
    }
    result = sceKernelGetSystemTimeWide_0032a05c();
    distance = ((u32) result) - value->s32_9640;
    word = (((s32) (((u64) result) >> 0x20)) - value->s32_9644) - ((u32) (((u32) result) < distance));
    delta = ((s32) word) >> 0x1f;
    distance = delta ^ distance;
    state = distance - delta;
    distance = (u32) (distance < state);
    delta = (delta ^ word) - delta;
    if ((((s32) (delta - distance)) < 1) && ((delta != distance) || (state < 0x989681)))
      goto label_3;
  }
  FUN_0032b70c(value, 8);
  label_1:
  thunk_FUN_0032c1c4(value);

  return;
}
