/* GT PSP EBOOT 0x00174c74 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00174c74(Arg0Object_bc8c3b *object)
{
  u8 *object_bytes = (u8 *) object;
  u32 *aux_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b7740);
  if ((((void *) object) != ((u32 *) ((s32) 0xfffffe64))) && ((offset = 4, (((void *) object) + 0x19c) != (((void *) object) + 0x1ac))))
  {
    aux_ptr = ((void *) object) + 0x1a8;
    do
    {
      offset = offset + (-1);
      FUN_002579ec(aux_ptr);
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-4));
    }
    while (offset != 0);
  }
  FUN_1eba_003e9dc4(((void *) object) + 0x18c);
  FUN_1eba_003e9dc4(((void *) object) + 0x184);
  offset = object->u32_74;
  if (offset != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)offset), gt_ptr_from_u32((object->u32_84 - offset) & 0xfffffffc), gt_ptr_from_u32(4));
  }
  thunk_FUN_003306b4(((void *) object) + 0x48);
  sceKernelDeleteLwMutex_00324dc4((Arg0Object_bc8c3b *) (object_bytes + 32));
  FUN_1eba_003e9d64((Arg0Object_bc8c3b *) (object_bytes + 24));
  FUN_1eba_002740b0(object);
  thunk_FUN_00331254(object, 0x210, 4);
  return;
}
