/* GT PSP EBOOT 0x001da240 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001da240(Arg0Object_c56dc9 *value, u32 *object2, u32 value3)
{
  Frame_001da240 frame;
  u32 *aux_ptr;
  LocalView_p2r9g_b07_00_001da240_tmp *object_ptr;
  u32 offset;
  LocalView_p2r9g_b07_00_001da240_ptr2 *item_ptr;
  object_ptr = (LocalView_p2r9g_b07_00_001da240_tmp *) (((u8 *) (((void *) value) + (((value->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x100);
  offset = (object_ptr->s32_8 - object_ptr->s32_4) >> 3;
  if (value3 < offset)
  {
    FUN_6c6e_003ed080(&object_ptr->s32_4, (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_4)) + (value3 * 8)), object_ptr->s32_8);
  }
  else
  {
    fn_str_vector_m_fill_insert_4878_003ed768(&object_ptr->s32_4, object_ptr->s32_8, value3 - offset, frame.slot_20);
  }
  if (value3 != 0)
  {
    offset = 0;
    do
    {
      object_ptr = (LocalView_p2r9g_b07_00_001da240_tmp *) ((__INTPTR_TYPE__) (offset * 8));
      offset = offset + 1;
      item_ptr = ((void *) object_ptr) + (*((s32 *) (((u8 *) (((void *) value) + (((value->s32_140 << 0x17) >> 0x1f) * (-0xc)))) + 0x104)));
      item_ptr->u32_0 = *object2;
      aux_ptr = (u32 *) (((u8 *) object2) + 4);
      object2 = (u32 *) (((u8 *) object2) + 8);
      item_ptr->u32_4 = *aux_ptr;
    }
    while (value3 != offset);
  }
  return;
}
