/* GT PSP EBOOT 0x003814dc - leaf helper */
#include "p2r4_b14_00.h"
s32 *gen_p2r4_b14_00_003814dc(Arg0Object_6fd758 *object, u32 value2, s32 value3)
{
  u8 word;
  LocalView_p2r4_b14_00_003814dc_ptr *object_ptr;
  s32 state;
  s32 offset;
  s32 *aux_ptr;
  object_ptr = fn_str_basic_string_s_create_755e_0038143c((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + value3), GT_LOAD_P(LocalView_p2r4_b14_00_003814dc_ptr, object->ptr_4), value2);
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
  word = gen_u8_004b3430;
  object_ptr->s32_0 = offset;
  object_ptr->s32_8 = 0;
  *(((u8 *) aux_ptr) + offset) = word;
  return aux_ptr;
}
