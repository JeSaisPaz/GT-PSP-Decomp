/* GT PSP EBOOT 0x000dba68 - leaf helper */
#include "p3_alclean_03.h"
void *p3al_p3_alclean_03_000dba68(Arg0Object_e70498 *value, Arg1Object_74e262 *value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  s32 state;
  void *aux_ptr;
  LocalView_p3_alclean_03_000dba68_ptr *object_ptr;
  s32 word;
  state = FUN_000d81f0(value);
  if (state != 0)
  {
    (*(u8 *) (void *) &GT_LOAD_P(LocalView_p3_alclean_03_NestedView_000dba68_1, value->ptr_130)->u32_0) = 0xff;
    state = FUN_000e04bc(GT_LOAD_P(void, value->voidptr_640), value2);
    if (state != 0)
    {
      aux_ptr = FUN_000e0924(value->u32_640);
      FUN_000d1108(((void *) value) + 4, aux_ptr);
      FUN_000db790(value);
      object_ptr = GT_LOAD_P(LocalView_p3_alclean_03_000dba68_ptr, value->ptr_148);
      if (object_ptr != 0)
      {
        if ((value2 == 0) || ((state = value2->s32_7c, state < 1)))
        {
          state = -1;
          (void) word;
        }
        else
        {
          (void) word;
        }
        aux_ptr = (void *) GT_LOAD_FN(Vcall_000dba68_2, GT_LOAD_P(Vtable_000dba68_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr);
        FUN_000e03d0(GT_LOAD_P(void, value->voidptr_640), aux_ptr, state);
        GT_LOAD_FN(Vcall_000dba68_1, GT_LOAD_P(Vtable_000dba68_obj1, ((LocalView_p3_alclean_03_000dba68_obj1 *) GT_LOAD_P(LocalView_p3_alclean_03_000dba68_ptr, value->ptr_148))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p3_alclean_03_000dba68_ptr, value->ptr_148), 1);
      }
      value->u8_5b5 = 0;
      FUN_8cdc_000d8784(value, 1);
      aux_ptr = FUN_000d832c(value, value3, 0);
      return aux_ptr;
    }
  }
  return 0;
}
