/* GT PSP EBOOT 0x003b4fa8 - leaf helper */
#include "p2r6_b14_01.h"
void p2r6_p2r6_b14_01_003b4fa8(VtableObject_p2r6_b14_01_004bd730 *object)
{
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r6_b14_01_003b4fa8_ptr3 *object_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bfb30);
  FUN_000f2284(((void *) object) + 0x844);
  temp_ptr = ((void *) object) + 0x840;
  if ((((void *) object) != ((u32 *) 0xffffffd0)) && ((object_ptr = ((void *) object) + 0x438, (((void *) object) + 0x30) != temp_ptr)))
  {
    offset = 2;
    (void) aux_ptr;
    while (1)
    {
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-1032));
      offset = offset + (-1);
      object_ptr = ((void *) object_ptr) + (-1032);
      GT_LOAD_FN(Vcall_003b4fa8_1, GT_LOAD_P(Vtable_003b4fa8_ptr3, object_ptr->ptr_0)->ptr_0)(temp_ptr);
      if (offset == 0)
        break;
      (void) aux_ptr;
    }

  }
  sceKernelDeleteLwMutex_00324dc4(((void *) object) + 4);
  FUN_1eba_002ee0e8(object);
  FUN_00360654(object);
  return;
}
