/* GT PSP EBOOT 0x000e7eb8 - leaf helper */
#include "p3_alclean_03.h"
void *p3al_p3_alclean_03_000e7eb8(Arg0Object_066c6b *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  void *aux_ptr;
  s32 state;
  s32 status;
  u32 mode;
  void *temp_ptr;
  temp_ptr = thunk_FUN_00305314();
  state = FUN_003059a4(temp_ptr, 0);
  status = GT_LOAD_FN(Vcall_000e7eb8_1, GT_LOAD_P(Vtable_000e7eb8_obj1, ((LocalView_p3_alclean_03_000e7eb8_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_a8)(((LocalView_p3_alclean_03_000e7eb8_obj1 *) GT_LOAD_P(void, value->voidptr_538)));
  if (status == 0)
  {
    mode = value->s32_560 + 1;
    value->u32_560 = mode;
    if (((u32) (state * 0x3c)) < mode)
    {
      thunk_FUN_00306988(0x1f);
      temp_ptr = 0;
    }
    else
    {
      temp_ptr = (void *) 1;
    }
  }
  else
  {
    state = GT_LOAD_FN(Vcall_000e7eb8_1, GT_LOAD_P(Vtable_000e7eb8_obj1, ((LocalView_p3_alclean_03_000e7eb8_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_a8)(((LocalView_p3_alclean_03_000e7eb8_obj1 *) GT_LOAD_P(void, value->voidptr_538)));
    if (state < 0)
    {
      thunk_FUN_00306988(0x20);
      temp_ptr = 0;
    }
    else
    {
      state = GT_LOAD_FN(Vcall_000e7eb8_1, GT_LOAD_P(Vtable_000e7eb8_obj1, ((LocalView_p3_alclean_03_000e7eb8_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_a8)(((LocalView_p3_alclean_03_000e7eb8_obj1 *) GT_LOAD_P(void, value->voidptr_538)));
      temp_ptr = (void *) 1;
      if (state == 1)
      {
        state = GT_LOAD_FN(Vcall_000e7eb8_1, GT_LOAD_P(Vtable_000e7eb8_obj1, ((LocalView_p3_alclean_03_000e7eb8_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_a0)(((LocalView_p3_alclean_03_000e7eb8_obj1 *) GT_LOAD_P(void, value->voidptr_538)));
        if ((state == 0) && ((state = GT_LOAD_FN(Vcall_000e7eb8_2, GT_LOAD_P(Vtable_000e7eb8_obj1, ((LocalView_p3_alclean_03_000e7eb8_obj1 *) GT_LOAD_P(void, value->voidptr_538))->ptr_0)->ptr_38)(GT_LOAD_P(void, value->voidptr_538), value->u32_a8, value2), state == 0)))
        {
          return 0;
        }
        temp_ptr = (void *) 2;
        value->u32_560 = 0;
      }
    }
  }
  return temp_ptr;
}
