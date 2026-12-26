/* GT PSP EBOOT 0x002433d0 - leaf helper */
#include "p2r9g_b09_00.h"
void *p2r9g_p2r9g_b09_00_002433d0(void *value, Arg1Object_9eba0d *object2)
{
  Frame_002433d0 frame;
  s8 state;
  s32 status;
  s8 *aux_ptr;
  u32 mode;
  u32 *temp_ptr;
  u32 offset;
  GT_STORE_P(frame.slot_44 , (void *) gen_arru8_00570fdc);
  if ((gen_data_00565524 < 10) && (((1 << (gen_data_00565524 & 0x1f)) & 0x3d8U) != 0))
  {
    aux_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    GT_STORE_P(frame.slot_40[0] , (void *) gen_arru8_00570fdc);
    if ((*((s32 *) (((u8 *) aux_ptr) + (-0xc)))) != 0)
    {
      offset = 0;
      do
      {
        state = *aux_ptr;
        if (state == '.')
        {
          mode = (*((s32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc)))) + 1;
          if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-8)))) < mode) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-4))))))
          {
            FUN_003824ec(frame.slot_40, mode);
            status = *((s32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc)));
          }
          else
          {
            status = *((s32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc)));
          }
          GT_LOAD_P(u8, frame.slot_40[0])[status] = 0x2c;
          *((u32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-4))) = 0;
          *((u32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc))) = mode;
          GT_LOAD_P(u8, frame.slot_40[0])[mode] = 0;
        }
        else
        {
          mode = (*((s32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc)))) + 1;
          if (((*((u32 *) (((u8 *) GT_LOAD_P(u8, frame.slot_40[0])) + (-8)))) < mode) || (0 < (*((s32 *) ((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, frame.slot_40[0]))) + (-4))))))))
          {
            FUN_003824ec(frame.slot_40, mode);
            status = *((s32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc)));
          }
          else
          {
            status = *((s32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc)));
          }
          GT_LOAD_P(u8, frame.slot_40[0])[status] = state;
          *((u32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc))) = mode;
          *((u32 *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-4))) = 0;
          GT_LOAD_P(u8, frame.slot_40[0])[mode] = 0;
        }
        offset = offset + 1;
        aux_ptr = GT_LOAD_P(void, object2->voidptr_0) + offset;
      }
      while (offset < (*((u32 *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (-0xc)))));
    }
    FUN_00381eb8(&frame.slot_48, GT_LOAD_P(u8, frame.slot_40[0]), &frame.slot_4d);
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_40[0]), gen_arru32_00570fd0))
    {
      FUN_0038142c(temp_ptr, &frame.slot_4e);
    }
    FUN_003815e0(&frame.slot_44, &frame.slot_48);
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_48), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_48) + (-0xc), &frame.slot_4f);
    }
  }
  else
  {
    FUN_003815e0(&frame.slot_44, object2);
  }
  FUN_2b5e_00381eb8(value, GT_LOAD_P(u8, frame.slot_44), frame.slot_4c);
  temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_44) + (-0xc));
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_44), gen_arru32_00570fd0))
  {
    FUN_0038142c(temp_ptr, &frame.slot_50);
  }
  return value;
}
