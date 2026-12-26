/* GT PSP EBOOT 0x001b2344 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b2344(Arg0Object_371e0f *object)
{
  Frame_001b2344 frame;
  void *aux_ptr;
  aux_ptr = FUN_00162434(object);
  if (aux_ptr != 0)
  {
    frame.slot_20[0] = 0;
    FUN_00162e24(object, frame.slot_20, 0);
    FUN_00162cf0(0, GenBitsF32((u32) 0xbf800000), object);
  }
  aux_ptr = FUN_00162370(object);
  if (aux_ptr == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(Vtable_001b2344_object, object->ptr_0);
  }
  else
  {
    frame.slot_20[0] = 0;
    FUN_56fb_00162e24(object, 0, frame.slot_20);
    FUN_00162cf0(GenBitsF32((u32) 0xbf800000), 0, object);
    aux_ptr = (void *) GT_LOAD_P(Vtable_001b2344_object, object->ptr_0);
  }
  aux_ptr = (void *) GT_LOAD_FN(Vcall_001b2344_1, GT_LOAD_P(Vtable_001b2344_object, object->ptr_0)->ptr_19c)(object);
  if (aux_ptr != 0)
  {
    for (aux_ptr = GT_LOAD_P(void, object->voidptr_f4); aux_ptr != 0; aux_ptr = FUN_91c7_00164a38(aux_ptr))
    {
      gen_p2_b06_00_001b2344(aux_ptr);
    }

  }
  return;
}
