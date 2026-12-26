/* GT PSP EBOOT 0x0030a6b0 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0030a6b0(Arg0Object_19ae9f *object)
{
  LocalView_p2_b12_00_0030a6b0_ptr *object_ptr;
  s8 state;
  FUN_00330888(((void *) object) + 4);
  object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0030a6b0_ptr, object->ptr_fc);
  object->s32_ec = 0;
  object->s32_104 = 0;
  object->s32_108 = 0;
  if (object_ptr == 0)
  {
    state = (s8) object->u8_68;
    object->u8_68 = 0;
    GT_LOAD_FN(Vcall_0030a6b0_2, GT_LOAD_P(Vtable_0030a6b0_object, object->ptr_0)->ptr_24)(object);
  }
  else
    if (object_ptr == 0)
  {
    state = '\0';
  }
  else
  {
    do
    {
      GT_LOAD_FN(Vcall_0030a6b0_1, GT_LOAD_P(Vtable_0030a6b0_obj1, ((LocalView_p2_b12_00_0030a6b0_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0))->ptr_0)->ptr_8)(((LocalView_p2_b12_00_0030a6b0_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0)));
      object->s32_104 = object->s32_104 + 1;
      object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0030a6b0_ptr, object_ptr->ptr_8);
    }
    while (object_ptr != 0);
    state = '\0';
  }
  FUN_73c9_00330b24(((void *) object) + 4);
  if (state == '\0')
  {
    return;
  }
  FUN_00309eb0(object);
  return;
}
