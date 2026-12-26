/* GT PSP EBOOT 0x003b4f14 - leaf helper */
#include "g2m_b14.h"
void *gen_g2m_b14_003b4f14(VtableObject_g2m_b14_004b9de8 *object)
{
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_g2m_b14_003b4f14_ptr3 *object_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bfb30);
  FUN_000f2284(((void *) object) + 0x844);
  temp_ptr = ((void *) object) + 0x840;
  if ((((void *) object) != ((u32 *) ((__INTPTR_TYPE__) 0xffffffd0))) && ((object_ptr = ((void *) object) + 0x438, (((void *) object) + 0x30) != temp_ptr)))
  {
    offset = 2;
    (void) aux_ptr;
    while (1)
    {
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-1032));
      offset = offset + (-1);
      object_ptr = ((void *) object_ptr) + (-1032);
      GT_LOAD_FN(Vcall_003b4f14_1, GT_LOAD_P(Vtable_003b4f14_ptr3, object_ptr->ptr_0)->ptr_0)(temp_ptr);
      if (offset == 0)
        break;
      (void) aux_ptr;
    }

  }
  sceKernelDeleteLwMutex_00324dc4(((void *) object) + 4);
  return FUN_002ee0e8(object);
}
