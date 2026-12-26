/* GT PSP EBOOT 0x001d8d6c - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001d8d6c(Arg0Object_0ea082 *value, void *value2, u32 value3)
{
  Frame_001d8d6c frame;
  LocalView_p2r9g_b07_00_001d8d6c_tmp *object_ptr;
  u32 offset;
  s32 delta;
  void *aux_ptr;
  frame.slot_30 = 0x3f800000;
  object_ptr = (LocalView_p2r9g_b07_00_001d8d6c_tmp *) (((u8 *) (((void *) value) + (((value->s32_140 << 0x16) >> 0x1f) * (-0xc)))) + 0x110);
  frame.slot_24 = 0x3f800000;
  frame.slot_28 = 0x3f800000;
  frame.slot_2c = 0x3f800000;
  offset = (object_ptr->s32_10 - object_ptr->s32_c) >> 4;
  if (value3 < offset)
  {
    FUN_00402570(&object_ptr->s32_c, object_ptr->s32_c + (value3 * 0x10), gt_ptr_from_u32(object_ptr->s32_10));
  }
  else
  {
    fn_str_vector_m_fill_insert_0040329c(&object_ptr->s32_c, object_ptr->s32_10, value3 - offset, &frame.slot_30);
  }
  if (value3 != 0)
  {
    offset = 0;
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_140);
    while (1)
    {
      delta = offset * 0x10;
      offset = offset + 1;
      FUN_001601c4(delta + (*((s32 *) (((u8 *) (((void *) value) + ((s32) ((((s32) (((u32) ((__UINTPTR_TYPE__) aux_ptr)) << 0x16)) >> 0x1f) * (-0xc))))) + 0x11c))), value2);
      if (value3 == offset)
        break;
      aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_140);
      value2 = ((u8 *) value2) + 0x10;
    }

  }
  return;
}
