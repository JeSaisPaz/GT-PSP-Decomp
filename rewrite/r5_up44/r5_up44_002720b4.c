/* GT PSP EBOOT 0x002720b4 - leaf helper */
#include "r5_up44.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up44_002720b4(GenObj_up44_arg0_c58012 *source_object, GenObj_up44_arg1_b5fdd0 *target_object)
{
  GenFrame_002720b4 frame;
  u32 byte_position;
  s32 slot;
  void *data_ptr;
  u32 scan_ptr;
  s32 stride;
  u32 byte_ptr;
  byte_ptr = (u32)((target_object->f_4 - target_object->f_0) >> 2);
  if (byte_ptr == 0)
  {
    callee_002656e4(frame.f_24);
    slot = source_object->f_4;
    byte_ptr = (u32)((slot - source_object->f_0) >> 2);
    if ((byte_ptr) < 2)
    {
      callee_9a86ce_004214a8(source_object, slot, 1 - byte_ptr, frame.f_24);
    }
    else
    {
      callee_2c4500_00420fdc(source_object, source_object->f_0 + 4, slot);
    }
    callee_00265d68(frame.f_24);
    callee_7587a7_0026623c(GT_LOAD_P(void, source_object->f_0_ptr), gen_arrs32_004f2fdc);
  }
  else
    if (byte_ptr == 1u)
  {
    callee_002656e4(frame.f_28);
    slot = source_object->f_4;
    byte_ptr = (u32)((slot - source_object->f_0) >> 2);
    if ((byte_ptr) < 2)
    {
      callee_9a86ce_004214a8(source_object, slot, 1 - byte_ptr, frame.f_28);
    }
    else
    {
      callee_2c4500_00420fdc(source_object, source_object->f_0 + 4, slot);
    }
    callee_00265d68(frame.f_28);
    callee_894777_0026623c(GT_LOAD_P(void, source_object->f_0_ptr), GT_LOAD_P(GenObj_up44_GenObjNest_002720b4_1, target_object->f_0_ptr));
  }
  else
    if (1 < ((s32) byte_ptr))
  {
    if (((u32) GT_LOAD_P(GenObj_up44_GenObjNest_002720b4_1, target_object->f_0_ptr)->f_0) == gen_data_004f2fdc)
    {
      callee_002656e4(frame.f_2c);
      byte_position = (source_object->f_4 - source_object->f_0) >> 2;
      if ((byte_ptr) < byte_position)
      {
        callee_c67a49_00420fdc(source_object, source_object->f_0 + (byte_ptr * 4), gt_ptr_from_u32(source_object->f_4));
      }
      else
      {
        callee_09caa6_004214a8(source_object, source_object->f_4, byte_ptr - byte_position, frame.f_2c);
      }
      callee_00265d68(frame.f_2c);
      slot = 0;
      if (0 < ((s32) (byte_ptr - 1)))
      {
        stride = 0;
        data_ptr = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
        while (1)
        {
          slot = slot + 1;
          data_ptr = (void *)((u8 *)data_ptr + stride);
          stride = slot * 4;
          callee_a2ad32_0026623c(data_ptr, (s32 *)((u8 *)GT_LOAD_P(GenObj_up44_GenObjNest_002720b4_1, target_object->f_0_ptr) + stride));
          if (((u32) slot) == ((u32) (byte_ptr - 1)))
            break;
          data_ptr = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
        }

      }
    }
    else
    {
      callee_002656e4(frame.f_30);
      slot = source_object->f_4;
      scan_ptr = byte_ptr + 1;
      byte_position = (slot - source_object->f_0) >> 2;
      if ((scan_ptr) < byte_position)
      {
        callee_053dce_00420fdc(source_object, source_object->f_0 + (scan_ptr * 4), slot);
      }
      else
      {
        callee_9a86ce_004214a8(source_object, slot, scan_ptr - byte_position, frame.f_30);
      }
      callee_00265d68(frame.f_30);
      byte_position = 0;
      slot = 0;
      do
      {
        byte_position = byte_position + 1;
        callee_a2ad32_0026623c((s32 *)((u8 *)GT_LOAD_P(void, source_object->f_0_ptr) + slot), (s32 *)((u8 *)GT_LOAD_P(GenObj_up44_GenObjNest_002720b4_1, target_object->f_0_ptr) + slot));
        slot = slot + 4;
      }
      while ((byte_ptr) != byte_position);
    }
    callee_00271db8(source_object);
  }
  return;
}
