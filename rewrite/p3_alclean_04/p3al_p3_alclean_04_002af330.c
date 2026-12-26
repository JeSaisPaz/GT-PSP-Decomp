/* GT PSP EBOOT 0x002af330 - leaf helper */
#include "p3_alclean_04.h"
Arg0Object_e7745f *p3al_p3_alclean_04_002af330(Arg0Object_e7745f *object, u32 value2)
{
  u8 word;
  s32 state;
  s32 offset;
  u8 *aux_ptr;
  u32 delta;
  void *cursor;
  GT_STORE_P(object->ptr_0 , (void *) ((void *) gen_arru8_00570fdc));
  do
  {
    state = FUN_e520_002aeb50(value2);
    if (state == (-1))
    {
      return object;
    }
    cursor = GT_LOAD_P(void, object->voidptr_0);
    delta = (*((s32 *) (cursor + (-0xc)))) + 1;
    if (((*((u32 *) (cursor + (-8)))) < delta) || (0 < (*((s32 *) (cursor + (-4))))))
    {
      FUN_70d5_003824ec(object, delta);
      cursor = GT_LOAD_P(void, object->voidptr_0);
      offset = *((s32 *) (cursor + (-0xc)));
    }
    else
    {
      offset = *((s32 *) (cursor + (-0xc)));
    }
    word = gen_u8_004b3430;
    *((s8 *) (cursor + offset)) = (s8) state;
    cursor = GT_LOAD_P(void, object->voidptr_0);
    *((u32 *) (cursor + (-4))) = 0;
    *((u32 *) (cursor + (-0xc))) = delta;
    *((u8 *) (cursor + delta)) = word;
  }
  while (state != 10);
  return object;
}
