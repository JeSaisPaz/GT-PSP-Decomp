/* GT PSP EBOOT 0x003078cc - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_003078cc(Arg0Object_15e710 *object, u32 value2)
{
  Frame_003078cc frame;
  u8 word;
  LocalView_p2r9g_b12_00_003078cc_ptr *object_ptr;
  s32 state;
  u32 value;
  u32 offset;
  s32 delta;
  LocalView_p2r9g_b12_00_003078cc_ptr2 *item_ptr;
  LocalView_p2r9g_b12_00_003078cc_tmp5 *node_ptr;
  FUN_00307630(object);
  FUN_00308c04(frame.slot_140);
  if (((s8) object->u8_8) == '\0')
  {
    FUN_0030899c(frame.slot_140, value2, 0, 0);
  }
  else
  {
    frame.slot_16c = object->u32_c;
    frame.slot_168 = object->u32_10;
    frame.slot_170 = 1;
    FUN_003089ac(frame.slot_140, value2, &frame.slot_170);
  }
  if (frame.slot_13c == 0)
  {
    frame.slot_174 = 0x10;
    GT_STORE_P(frame.slot_178 , (void *) (&frame.slot_164));
    FUN_00308650(frame.slot_140, &frame.slot_178);
    if (((((frame.slot_164 << 0x18) | (((frame.slot_164 >> 8) & 0xff) << 0x10)) | (((frame.slot_164 >> 0x10) & 0xff) << 8)) | (frame.slot_164 >> 0x18)) == 0x33627067)
    {
      GT_STORE_P(frame.slot_180 , (void *) (&frame.slot_154));
      frame.slot_17c = 0x10;
      node_ptr = 0;
      FUN_00308650(frame.slot_140, &frame.slot_180);
      offset = (((frame.slot_14c << 0x18) | (((frame.slot_14c >> 8) & 0xff) << 0x10)) | (((frame.slot_14c >> 0x10) & 0xff) << 8)) | (frame.slot_14c >> 0x18);
      object_ptr = (void *) FUN_003274d8(0x10, offset);
      item_ptr = ((void *) object_ptr) + 0x20;
      object_ptr->u32_0 = frame.slot_164;
      frame.slot_184 = offset - 0x20;
      object_ptr->u32_4 = frame.slot_160;
      object_ptr->u32_8 = frame.slot_15c;
      object_ptr->u32_c = frame.slot_158;
      object_ptr->u32_10 = frame.slot_154;
      object_ptr->u32_14 = frame.slot_150;
      object_ptr->u32_18 = frame.slot_14c;
      object_ptr->u32_1c = frame.slot_148;
      GT_STORE_P(frame.slot_188 , (void *) item_ptr);
      FUN_00308650(frame.slot_140, &frame.slot_188);
      FUN_00307508(object_ptr);
      offset = object_ptr->u32_c;
      while (word = ((s32) (((u32) ((__UINTPTR_TYPE__) node_ptr)))) < ((s32) (((u32) ((s32) ((((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18)))))), node_ptr = ((void *) node_ptr) + 1, word)
      {
        offset = item_ptr->u32_8;
        value = item_ptr->u32_4;
        item_ptr = ((void *) item_ptr) + 0x10;
        frame.slot_190 = (((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18);
        frame.slot_18c = (((((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18)) + 0xf) & 0xfffffff0;
        FUN_00308650(frame.slot_140, &frame.slot_190);
        offset = object_ptr->u32_c;
      }

      FUN_003071f8(object_ptr, object_ptr);
      GT_STORE_P(object->ptr_4 , (void *) object_ptr);
      object->u32_0 = 0;
    }
    FUN_00308778(frame.slot_140);
    node_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    if (node_ptr == 0)
    {
      if (GT_LOAD_P(LocalView_p2r9g_b12_00_003078cc_ptr, object->ptr_4) == 0)
        goto label_1;
      state = GT_LOAD_FN(Vcall_003078cc_1, object->ptr_14);
    }
    else
    {
      state = GT_LOAD_FN(Vcall_003078cc_1, object->ptr_14);
    }
    delta = 0;
    if (state != 0)
    {
      while (1)
      {
        if (node_ptr == 0)
        {
          offset = GT_LOAD_P(LocalView_p2r9g_b12_00_003078cc_ptr, object->ptr_4)->u32_c;
          offset = (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18);
        }
        else
        {
          offset = node_ptr->u32_c;
        }
        if (((s32) offset) <= delta)
          break;
        GT_LOAD_FN(Vcall_003078cc_1, object->ptr_14)(object, delta);
        node_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
        delta = delta + 1;
      }

    }
  }
  label_1:
  FUN_00308808(frame.slot_140);

  return;
}
