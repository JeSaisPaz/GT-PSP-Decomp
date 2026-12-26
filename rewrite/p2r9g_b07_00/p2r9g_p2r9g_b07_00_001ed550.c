/* GT PSP EBOOT 0x001ed550 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001ed550(Arg0Object_cb2046 *value, u32 value2)
{
  Frame_001ed550 frame;
  void *aux_ptr;
  void *temp_ptr;
  FUN_00272aa0(frame.slot_20);
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_24);
  temp_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) aux_ptr) - value->s32_20)))) >> 2));
  if (value2 < ((u32) ((__UINTPTR_TYPE__) temp_ptr)))
  {
    FUN_00381798(&value->s32_20, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_20)) + (value2 * 4)), aux_ptr);
  }
  else
  {
    fn_str_vector_m_fill_insert_fixae495c_00381f30(&value->s32_20, aux_ptr, value2 - ((s32) ((__INTPTR_TYPE__) temp_ptr)), frame.slot_20);
  }
  FUN_002579ec(frame.slot_20);
  return;
}
