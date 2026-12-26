/* GT PSP EBOOT 0x001c1148 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001c1148(u32 value, u32 value2, s32 value3, Arg3Object_0e669a *object4, Arg4Object_cd63f9 *object5)
{
  Frame_001c1148 frame;
  u32 *aux_ptr;
  LocalView_p2r9g_b07_00_001c1148_ptr2 *object_ptr;
  u32 *cursor;
  float *scan_ptr;
  float *temp_ptr;
  u32 *call_ptr;
  u32 *data_ptr;
  u32 *work_ptr;
  frame.slot_54 = value2;
  frame.slot_50 = value3;
  GT_STORE_P(frame.slot_5c , (void *) FUN_001a4b20(value));
  if (GT_LOAD_P(float, frame.slot_5c)[0] == 1.0f)
  {
    if (GT_LOAD_P(float, frame.slot_5c)[1] != 0.0f)
    {
      GT_STORE_P(frame.slot_58 , 0);
      goto label_1;
    }
    if (GT_LOAD_P(float, frame.slot_5c)[2] != 0.0f)
    {
      GT_STORE_P(frame.slot_58 , 0);
      goto label_1;
    }
    if (GT_LOAD_P(float, frame.slot_5c)[3] != 0.0f)
    {
      GT_STORE_P(frame.slot_58 , 0);
      goto label_1;
    }
    if (GT_LOAD_P(float, frame.slot_5c)[4] != 1.0f)
    {
      GT_STORE_P(frame.slot_58 , 0);
      goto label_1;
    }
    if (GT_LOAD_P(float, frame.slot_5c)[5] != 0.0f)
    {
      GT_STORE_P(frame.slot_58 , 0);
      goto label_1;
    }
    GT_STORE_P(frame.slot_58 , GT_LOAD_P(float, frame.slot_5c));
    if (GT_LOAD_P(float, frame.slot_5c)[8] == 1.0f)
      goto label_1;
  }
  GT_STORE_P(frame.slot_58 , 0);
  label_1:
  FUN_001a4bf4(value);

  aux_ptr = (void *) FUN_003510e0(frame.slot_50 * 0x1c);
  if (0 < frame.slot_50)
  {
    data_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
    call_ptr = (u32 *) (((u8 *) aux_ptr) + 8);
    object_ptr = (LocalView_p2r9g_b07_00_001c1148_ptr2 *) (((u8 *) aux_ptr) + 12);
    temp_ptr = (void *) (((u8 *) aux_ptr) + 16);
    scan_ptr = (void *) (((u8 *) aux_ptr) + 20);
    cursor = (u32 *) (((u8 *) aux_ptr) + 24);
    frame.slot_60 = 0;
    work_ptr = aux_ptr;
    do
    {
      *work_ptr = object5->u32_0;
      *data_ptr = object5->u32_4;
      *call_ptr = 0xffffffff;
      object_ptr->u8_0 = 0;
      object_ptr->u8_1 = 0;
      object_ptr->u8_2 = 0x7f;
      object_ptr->u8_3 = 0;
      if (GT_LOAD_P(float, frame.slot_58) == 0)
      {
        GT_STORE_P(frame.slot_40 , (void *) aux_ptr);
        FUN_00346d64(&frame.slot_70, GT_LOAD_P(float, frame.slot_5c), object4);
        aux_ptr = (void *) GT_LOAD_P(u32, frame.slot_40);
      }
      else
      {
        frame.slot_70 = GenAddF(object4->f32_0, GT_LOAD_P(float, frame.slot_58)[6]);
        frame.slot_6c = GenAddF(object4->f32_4, GT_LOAD_P(float, frame.slot_58)[7]);
      }
      object5 = ((void *) object5) + 8;
      frame.slot_60 = frame.slot_60 + 1;
      work_ptr = (u32 *) (((u8 *) work_ptr) + 28);
      data_ptr = (u32 *) (((u8 *) data_ptr) + 28);
      *temp_ptr = frame.slot_70;
      call_ptr = (u32 *) (((u8 *) call_ptr) + 28);
      object_ptr = ((void *) object_ptr) + 0x1c;
      object4 = ((void *) object4) + 8;
      temp_ptr = (float *) (((u8 *) temp_ptr) + 28);
      *scan_ptr = frame.slot_6c;
      scan_ptr = scan_ptr + 7;
      *cursor = 0;
      cursor = cursor + 7;
    }
    while (frame.slot_50 != frame.slot_60);
  }
  FUN_003515f8(aux_ptr);
  FUN_003516a0(0, 0, 0x103, 0x101, 3, 0x103);
  FUN_00351588(frame.slot_54, frame.slot_50);
  return;
}
