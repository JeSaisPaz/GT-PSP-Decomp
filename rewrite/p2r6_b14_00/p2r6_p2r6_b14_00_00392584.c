/* GT PSP EBOOT 0x00392584 - leaf helper */
#include "p2r6_b14_00.h"
void p2r6_p2r6_b14_00_00392584(u32 value, Arg1Object_64437e *value2)
{
  Frame_00392584 frame;
  u8 word;
  s32 state;
  LocalView_p2r6_b14_00_00392584_tmp2 *object_ptr;
  u32 *aux_ptr;
  s32 status;
  (void) value;
  if (value2 != 0)
  {
    if ((value2 != ((void *) ((__INTPTR_TYPE__) (-0x98)))) && ((((void *) value2) + 0x98) != (((void *) value2) + 0xbc)))
    {
      object_ptr = ((void *) value2) + 0xb0;
      do
      {
        aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_8)) + (-0xc));
        if (aux_ptr != gen_arru32_00571298)
        {
          state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_8)) + (-4)), 0xffffffff);
          if (state < 1)
          {
            thunk_FUN_182d_00331254(aux_ptr, frame.slot_2f);
          }
        }
        word = (((void *) value2) + 0x98) != object_ptr;
        object_ptr = ((void *) object_ptr) + (-12);
      }
      while (word);
    }
    aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value2->voidptr_88)) + (-0xc));
    if ((aux_ptr != gen_arru32_00571298) && ((status = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, value2->voidptr_88)) + (-4)), 0xffffffff), status < 1)))
    {
      thunk_FUN_182d_00331254(aux_ptr, &frame.slot_30);
    }
    FUN_00360654(value2);
  }
  return;
}
