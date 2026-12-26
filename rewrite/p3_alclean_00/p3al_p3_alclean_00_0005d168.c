/* GT PSP EBOOT 0x0005d168 - leaf helper */
#include "p3_alclean_00.h"
void *p3al_p3_alclean_00_0005d168(Arg0Object_95ccbb *value, void *value2, s32 value3, s32 value4, u32 value5_word)
{
  u8 value5 = (u8) value5_word;
  s32 state;
  void *aux_ptr;
  LocalView_p3_alclean_00_0005d168_tmp3 *object_ptr;
  s32 status;
  s32 offset;
  u32 result;
  s32 mode;
  u8 flag;
  flag = value5 ^ 1;
  if (value4 != 0)
  {
    mode = ((u32 *) GT_LOAD_P(LocalView_p3_alclean_00_0005d168_tmp3, value->ptr_3f50))[1];
    if (0 < mode)
    {
      object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_0005d168_tmp3, value->ptr_3f50)->voidptr_0);
      offset = 0;
      state = object_ptr->s32_2c;
      while (1)
      {
        status = object_ptr->s32_1c;
        offset = offset + 1;
        if ((((state != (-1)) || ((state = status, status != (-1)))) && (state == value3)) && ((*((s8 *) ((((u8 *) (((void *) value) + (value3 * 0x50))) + value4) + 0x4124))) == status))
        {
          flag = 1;
          goto label_1;
        }
        if (mode == offset)
          break;
        state = object_ptr->s32_1b4;
        object_ptr = ((void *) object_ptr) + 0x188;
      }

    }
    flag = 0;
  }
  label_1:
  aux_ptr = FUN_0035e344(0x120);

  FUN_00092a08(aux_ptr, value->u32_5f4, value3);
  if (flag == 0)
  {
    FUN_00091e74(aux_ptr, 0, 0, 0xffffffff);
    return aux_ptr;
  }
  mode = FUN_0009379c(value2);
  state = FUN_0009317c(value2);
  object_ptr = 0;
  if (state == 0)
  {
    if (value5 != 0)
    {
      result = value->u32_5b8;
      goto label_2;
    }
    object_ptr = (LocalView_p3_alclean_00_0005d168_tmp3 *) (((u8 *) (((void *) value) + (mode * 0x268))) + 0xd8);
  }
  result = value->u32_5b8;
  label_2:
  FUN_9f91_00091e74(aux_ptr, result, object_ptr, mode);

  return aux_ptr;
}
