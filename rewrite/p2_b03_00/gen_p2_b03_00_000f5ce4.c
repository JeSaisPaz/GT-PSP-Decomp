/* GT PSP EBOOT 0x000f5ce4 - leaf helper */
#include "p2_b03_00.h"
s32 gen_p2_b03_00_000f5ce4(Arg0Object_f4f6f0 *object, u32 value2, u32 value3, u32 value4, u8 *object5, s32 value6, s32 value7, u32 value8_word)
{
  u8 value8 = (u8) value8_word;
  Frame_000f5ce4 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 state;
  LocalView_p2_b03_00_000f5ce4_tmp2 *object_ptr;
  u32 *aux_ptr;
  s32 offset;
  u8 *temp_ptr;
  temp_ptr = object5;
  if (object5 == 0)
  {
    temp_ptr = gen_arru8_00486444;
  }
  state = FUN_002ffbd0(GT_LOAD_P(LocalView_p2_b03_00_000f5ce4_tmp2, object->ptr_0)->u32_1c, value2, value4, temp_ptr, value6, value7, value8, 0, 0, 0x1000, 1);
  if (state < 0)
  {
    state = 0;
  }
  else
  {
    object_ptr = FUN_fix223ba9_002ffbb4(GT_LOAD_P(LocalView_p2_b03_00_000f5ce4_tmp2, object->ptr_0)->u32_1c, state);
    if ((value7 == 0) && ((object5 == 0) && (value6 == 0)))
    {
      FUN_002fbecc(object_ptr);
    }
    if ((value6 == 0) && (value7 == 0))
    {
      object_ptr->u16_e2 = object_ptr->u16_e2 | 4;
    }
    frame.slot_30[0] = (((u32) ((u16) ((((u32) frame.slot_30[0]) >> 16) & 65535))) << 16) | ((u16) ((s16) state));
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5ce4_tmp2, object->ptr_0);
    frame.slot_30[0] = ((frame.slot_30[0] & 0x8000ffff) | ((value3 & 0x7fff) << 0x10)) | 0x80000000;
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
    if (aux_ptr == GT_LOAD_P(void, object_ptr->voidptr_c))
    {
      fn_str_vector_m_insert_aux_003b7a44(((void *) object_ptr) + 4, aux_ptr, frame.slot_30);
    }
    else
    {
      if (aux_ptr == 0)
      {
        offset = 0;
      }
      else
      {
        *aux_ptr = frame.slot_30[0];
        offset = object_ptr->s32_8;
      }
      object_ptr->s32_8 = offset + 4;
    }
  }
  return state;
}
