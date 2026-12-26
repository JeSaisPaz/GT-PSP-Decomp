/* GT PSP EBOOT 0x000962a4 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_000962a4(Arg0Object_02f44d *value)
{
  LocalView_p3_alclean_02_000962a4_ptr *object_ptr;
  s32 state;
  LocalView_p3_alclean_02_000962a4_tmp2 *item_ptr;
  u32 *aux_ptr;
  s32 offset;
  void *temp_ptr;
  s32 delta;
  delta = 0;
  FUN_003529a0();
  temp_ptr = value;
  do
  {
    item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) value) + (((u32) (delta != 0)) * 0x10))) + 0x40)));
    if ((item_ptr != 0) && ((aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_68), aux_ptr != 0)))
    {
      offset = 0;
      FUN_002f4904(*aux_ptr, aux_ptr);
      item_ptr = (LocalView_p3_alclean_02_000962a4_tmp2 *) (((u8 *) temp_ptr) + 0x70);
      do
      {
        object_ptr = (void *) GT_LOAD_FN(Vcall_000962a4_1, GT_LOAD_P(Vtable_000962a4_obj1, ((LocalView_p3_alclean_02_000962a4_obj1 *) GT_LOAD_P(LocalView_p3_alclean_02_000962a4_ptr, value->ptr_b04))->ptr_0)->ptr_40)(GT_LOAD_P(LocalView_p3_alclean_02_000962a4_ptr, value->ptr_b04), (delta * 2) + offset);
        if (item_ptr->s8_d8 != '\0')
        {
          state = GT_LOAD_FN(Vcall_000962a4_2, GT_LOAD_P(Vtable_000962a4_ptr, object_ptr->ptr_0)->ptr_24)(object_ptr);
          if (state != 0)
          {
            FUN_003528dc(((void *) item_ptr) + 0x14);
            FUN_002f5e88(*aux_ptr, offset, aux_ptr, 0);
          }
        }
        offset = offset + 1;
        item_ptr = ((void *) item_ptr) + 0xd4;
      }
      while (offset != 2);
      FUN_002f4434(*aux_ptr);
    }
    delta = delta + 1;
    temp_ptr = ((u8 *) temp_ptr) + 0x1a8;
  }
  while (delta != 2);
  FUN_00352940();
  return;
}
