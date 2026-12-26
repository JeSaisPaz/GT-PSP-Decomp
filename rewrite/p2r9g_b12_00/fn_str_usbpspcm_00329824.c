/* GT PSP EBOOT 0x00329824 - leaf helper */
#include "p2r9g_b12_00.h"
u32 fn_str_usbpspcm_00329824(u32 value, u32 *object2)
{
  Frame_00329824 frame;
  u32 *aux_ptr;
  s32 state;
  s32 status;
  void *temp_ptr;
  s32 offset;
  s32 mode;
  u32 result;
  u32 delta;
  u32 distance;
  s32 stride;
  void *call_ptr;
  (void) value;
  result = *object2;
  frame.slot_64[1] = 8;
  frame.slot_64[2] = 0x40;
  state = sceKernelCreateFpl_00476980(gen_str_004b1454, 2, 0, 0x10000, 1, (u32 *) (((u8 *) frame.slot_64) + 4));
  if ((-1) < state)
  {
    status = sceKernelTryAllocateFpl_00476a40(state, &frame.slot_70);
    if ((-1) < status)
    {
      frame.slot_64[3] = 0xc;
      frame.slot_50 = 0;
      frame.slot_64[4] = result;
      status = sceIoDevctl_00476820(gen_str_004b142c, 0x3435005, (u32 *) (((u8 *) frame.slot_64) + 12), 0xc, frame.slot_4c, 0x10);
      if (status < 0)
      {
        sceKernelDeleteFpl_004769b8(state);
        gen_data_00564cf8 = 3;
        return 0;
      }
      status = sceIoOpen_00476870(frame.slot_4c, 3, 0);
      if (status < 0)
      {
        sceKernelDeleteFpl_004769b8(state);
        gen_data_00564cf8 = 4;
        return 0;
      }
      gen_data_00564cf8 = 5;
      call_ptr = (void *) FUN_003297d8(status);
      if (((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0)
      {
        sceKernelDeleteFpl_004769b8(state);
      }
      GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00329824_1, frame.slot_70)->u32_0 = gen_data_00564d50;
      call_ptr = (void *) sceIoWrite_00476818(status, GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00329824_1, frame.slot_70), 4);
      if (((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0)
      {
        gen_data_00564cf8 = 6;
        sceKernelDeleteFpl_004769b8(state);
      }
      call_ptr = (void *) FUN_0032978c(status);
      if (((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0)
      {
        sceKernelDeleteFpl_815e_004769b8(state, GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00329824_1, frame.slot_70));
      }
      call_ptr = (void *) sceIoRead_00476830(status, GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00329824_1, frame.slot_70), 4);
      if (((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0)
      {
        gen_data_00564cf8 = 7;
        sceKernelDeleteFpl_004769b8(state);
      }
      frame.slot_6c = GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00329824_1, frame.slot_70)->u32_0;
      if (frame.slot_6c != 0)
      {
        gen_data_00564cf8 = 7;
        sceKernelDeleteFpl_004769b8(state);
      }
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00329824_1, frame.slot_70);
      call_ptr = GT_LOAD_P(void, gen_ptr_00564d54);
      delta = gen_data_00564d50;
      if (((s32) gen_s32_00564d50) < 0x10001)
      {
        distance = gen_data_00564d50;
      }
      else
      {
        distance = 0x10000;
      }
      offset = FUN_e041_003297d8(status);
      if ((-1) < offset)
      {
        do
        {
          if (delta == 0)
            goto label_1;
          delta = delta - distance;
          FUN_32b2_00375a88(aux_ptr, call_ptr, distance);
          call_ptr = ((u8 *) call_ptr) + (s32) distance;
          if ((delta == 0) && ((offset = FUN_003292cc(status), offset < 0)))
            goto label_1;
          offset = sceIoWrite_db9e_00476818(status, aux_ptr, distance);
          if (((s32) delta) < 0x10001)
          {
            distance = delta;
          }
          else
          {
            distance = 0x10000;
          }
        }
        while ((-1) < offset);
        gen_data_00564cf8 = 6;
        label_1:
        call_ptr = (void *) FUN_0032978c(status);

        if ((-1) < ((s32) ((__UINTPTR_TYPE__) call_ptr)))
        {
          sceIoRead_2cf2_00476830(status, aux_ptr, 4);
        }
      }
      call_ptr = GT_LOAD_P(void, gen_ptr_00564d54);
      offset = FUN_003292cc(status);
      stride = -1;
      if ((-1) < offset)
      {
        stride = 0;
        frame.slot_64[0] = 0;
        do
        {
          offset = sceIoRead_db9e_00476830(status, GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00329824_1, frame.slot_70), 0x10000);
          if (offset < 1)
          {
            if (offset < 0)
            {
              gen_data_00564cf8 = 7;
              stride = -1;
            }
            break;
          }
          mode = FUN_48cc_00332170(GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00329824_1, frame.slot_70), call_ptr, offset);
          frame.slot_64[0] = offset + frame.slot_64[0];
          if (frame.slot_64[0] < gen_data_00564d50)
          {
            call_ptr = ((u8 *) call_ptr) + offset;
          }
          stride = stride + ((u32) (mode != 0));
        }
        while (0xffff < offset);
        call_ptr = (void *) FUN_003297d8(status);
        if (((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0)
        {
          stride = -1;
        }
        else
        {
          call_ptr = (void *) sceIoWrite_00476818(status, frame.slot_64, 4);
          if (((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0)
          {
            stride = -1;
          }
        }
      }
      frame.slot_68 = stride;
      sceIoWrite_2cf2_00476818(status, &frame.slot_68, 4);
      sceIoClose_00476840(status);
      gen_data_00564cf8 = 1;
      sceKernelDeleteFpl_004769b8(state);
      result = sceKernelExitDeleteThread_00476a68(0);
      return result;
    }
    sceKernelDeleteFpl_004769b8(state);
  }
  gen_data_00564cf8 = 2;
  return 0;
}
