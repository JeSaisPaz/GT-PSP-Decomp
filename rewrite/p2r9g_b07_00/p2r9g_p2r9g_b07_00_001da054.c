/* GT PSP EBOOT 0x001da054 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001da054(Arg0Object_ff8ea7 *value, u32 value2)
{
  Frame_001da054 frame;
  void *aux_ptr;
  void *temp_ptr;
  value = (Arg0Object_ff8ea7 *) (((u8 *) (((void *) value) + (((value->s32_140 << 0x18) >> 0x1f) * (-0xc)))) + 0xe0);
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
  temp_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) aux_ptr) - value->s32_c)))) >> 3));
  if (value2 < ((u32) ((__UINTPTR_TYPE__) temp_ptr)))
  {
    FUN_003ed080(&value->s32_c, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_c)) + (value2 * 8)), aux_ptr);
  }
  else
  {
    fn_str_vector_m_fill_insert_fixae495c_003ed768(&value->s32_c, aux_ptr, value2 - ((s32) ((__INTPTR_TYPE__) temp_ptr)), frame.slot_20);
  }
  return;
}
