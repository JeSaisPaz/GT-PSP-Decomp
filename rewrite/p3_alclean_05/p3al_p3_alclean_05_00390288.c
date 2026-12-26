/* GT PSP EBOOT 0x00390288 - leaf helper */
#include "p3_alclean_05.h"
s32 *p3al_p3_alclean_05_00390288(Arg0Object_2e058f *object, u32 value2, s32 value3)
{
  u8 word;
  LocalView_p3_alclean_05_00390288_ptr *object_ptr;
  s32 state;
  s32 offset;
  s32 *aux_ptr;
  object_ptr = fn_str_basic_string_s_create_0038fb20((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + value3), GT_LOAD_P(LocalView_p3_alclean_05_00390288_ptr, object->ptr_4), value2);
  state = object->s32_0;
  aux_ptr = (void *) (&object_ptr->s8_c);
  offset = 0;
  if (state != 0)
  {
    if (state == 1)
    {
      object_ptr->s8_c = (s8) object->u8_c;
      offset = object->s32_0;
    }
    else
    {
      FUN_c4f7_00375a88(aux_ptr, &object->u8_c, state);
      offset = object->s32_0;
    }
  }
  word = gen_u8_004bb760;
  object_ptr->s32_0 = offset;
  object_ptr->s32_8 = 0;
  *(((u8 *) aux_ptr) + offset) = word;
  return aux_ptr;
}
