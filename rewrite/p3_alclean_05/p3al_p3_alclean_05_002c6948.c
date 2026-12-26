/* GT PSP EBOOT 0x002c6948 - leaf helper */
#include "p3_alclean_05.h"
u32 p3al_p3_alclean_05_002c6948(Arg0Object_e7745f *object)
{
  u32 word;
  word = 0x80001000;
  if (object->s32_0 == 0)
  {
    GT_STORE_P(object->ptr_0 , (void *) ((void *) gen_arru8_004fc1b4));
    word = 0;
  }
  return word;
}
