/* GT PSP EBOOT 0x00475e44 - leaf helper */
#include "r8u_t29.h"

void r8u_t29_00475e44(s32 *object, GenObj_t29_arg1_1d5151 *object2)
{
  s32 offset;
  s32 word;
  s32 word2;
  s32 offset2;
  word = object2->f_c;
  offset = *((s32 *) (void *) ((u8 *) GT_LOAD_P(void, object2->f_0) + (-0xc)));
  *object = (s32) r8u_ptr_word(GT_LOAD_P(void, object2->f_0));
  *((s32 *) (void *) ((u8 *) object + offset)) = word;
  gen_callee_004746b4((void *) (object + 1));
  word2 = object2->f_8;
  offset2 = *((s32 *) (void *) ((u8 *) GT_LOAD_P(void, object2->f_4) + (-0xc)));
  *object = (s32) r8u_ptr_word(GT_LOAD_P(void, object2->f_4));
  *((s32 *) (void *) ((u8 *) object + offset2)) = word2;
  return;
}
