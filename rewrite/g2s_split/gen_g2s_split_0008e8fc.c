/* GT PSP EBOOT 0x0008e8fc - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0008e8fc(Arg0Object_579f8f *value)
{
  LocalView_g2s_split_0008e8fc_tmp *object_ptr;
  u32 word;
  s32 offset;
  object_ptr = (void *) FUN_91c7_0008b548(((void *) value) + 8);
  offset = 0;
  while (1)
  {
    word = object_ptr->u32_d8;
    if (((s32) ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18))) <= offset)
      break;
    word = object_ptr->u32_dc;
    word = *((u32 *) ((__INTPTR_TYPE__) ((offset * 0x20) + ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)))));
    FUN_899d_0008e1e0(value, object_ptr, offset, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18), value->u32_8c, value->u32_94, 1);
    offset = offset + 1;
  }

  return;
}
