/* GT PSP EBOOT 0x002cee04 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002cee04(Arg0Object_dd7932 *value)
{
  s16 state;
  u32 *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b11_00_002cee04_ptr2 *object_ptr;
  LocalView_p2r9g_b11_00_002cee04_tmp2 *item_ptr;
  void *call_ptr;
  u32 *data_ptr;
  u8 *cursor;
  s32 word;
  cursor = ((void *) value) + 0x40b0;
  data_ptr = &value->u32_29c;
  FUN_003304e0(cursor);
  thunk_FUN_002b5cb0(value->u32_29c);
  state = value->s16_2a4;
  while ((-1) < state)
  {
    item_ptr = (LocalView_p2r9g_b11_00_002cee04_tmp2 *) (((u8 *) (&value->s16_2a4)) + (state * 0x7c));
    temp_ptr = ((void *) item_ptr) + 0xc;
    if (temp_ptr == 0)
      break;
    FUN_002ce2d4(value, temp_ptr);
    state = item_ptr->s16_12;
  }

  thunk_FUN_002b5cfc(*data_ptr);
  FUN_0033057c(cursor);
  sceKernelDeleteLwMutex_00324dc4(cursor);
  cursor = ((void *) value) + 0x40b0;
  if ((value != ((void *) ((__INTPTR_TYPE__) (-0x2b0)))) && ((object_ptr = ((void *) value) + 0x4034, ((void *) (((u8 *) value) + 0x2b0)) != cursor)))
  {
    word = 0x80;
    (void) aux_ptr;
    while (1)
    {
      call_ptr = cursor + (-0x7c);
      item_ptr = (LocalView_p2r9g_b11_00_002cee04_tmp2 *) ((__INTPTR_TYPE__) (((u32) word) + (-1)));
      object_ptr = (LocalView_p2r9g_b11_00_002cee04_ptr2 *) (((u8 *) object_ptr) + (-124));
      GT_LOAD_FN(Vcall_002cee04_1, GT_LOAD_P(Vtable_002cee04_ptr2, object_ptr->ptr_0)->ptr_0)(call_ptr, 0);
      if (item_ptr == 0)
        break;
      (void) aux_ptr;
    }

  }
  object_ptr = (void *) GT_LOAD_P(void, value->voidptr_2a0);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_002cee04_1, GT_LOAD_P(Vtable_002cee04_ptr2, object_ptr->ptr_0)->ptr_0)(object_ptr, *data_ptr);
    *data_ptr = 0;
    value->u32_2a0 = 0;
  }
  return;
}
