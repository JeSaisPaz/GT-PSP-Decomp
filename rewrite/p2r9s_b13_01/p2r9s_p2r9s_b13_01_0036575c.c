/* GT PSP EBOOT 0x0036575c - leaf helper */
#include "p2r9s_b13_01.h"
s32 p2r9s_p2r9s_b13_01_0036575c(u32 value, u32 value2, Arg2Object_cf6f24 *object3)
{
  Frame_0036575c frame;
  s32 *aux_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  s32 offset;
  s32 state;
  u32 status_value;
  u32 delta;
  LocalView_p2r9s_b13_01_0036575c_ptr2 *object_ptr;
  u64 op_result;
  u64 computed;
  u64 response;
  u64 outcome;
  u32 return_value;
  call_result = gen_data_004b2814;
  status_value = gen_data_004b2810;
  object_ptr = (void *) frame.slot_70;
  delta = value2 & 0x7fffffff;
  if (((s32) delta) < 0x3fe921fc)
  {
    object3->u32_0 = value;
    object3->u32_4 = value2;
    object3->u32_8 = 0;
    object3->u32_c = 0;
    return 0;
  }
  if (((s32) delta) < 0x4002d97c)
  {
    if (((s32) value2) < 1)
    {
      op_result = FUN_0036d328(value, value2, gen_data_004b27c8, gen_data_004b27cc);
      call_result = gen_data_004b27d4;
      status_value = gen_data_004b27d0;
      out_value = (u32) (((u64) op_result) >> 0x20);
      result = (u32) op_result;
      if (delta == 0x3ff921fb)
      {
        frame.slot_44 = -1;
        op_result = FUN_0036d328(result, out_value, gen_data_004b27d8, gen_data_004b27dc);
        call_result = gen_data_004b27e4;
        status_value = gen_data_004b27e0;
        result = (u32) (((u64) op_result) >> 0x20);
        computed = FUN_0036d328((s32) op_result, result, gen_data_004b27e0, gen_data_004b27e4);
        object3->u64_0 = computed;
        op_result = FUN_0036d2b0((s32) op_result, result, (s32) computed, (s32) (((u64) computed) >> 0x20));
        op_result = FUN_0036d328((s32) op_result, (s32) (((u64) op_result) >> 0x20), status_value, call_result);
        object3->u64_8 = op_result;
        return frame.slot_44;
      }
      frame.slot_44 = -1;
      op_result = FUN_0036d328(result, out_value, gen_data_004b27d0, gen_data_004b27d4);
      object3->u64_0 = op_result;
      op_result = FUN_0036d2b0(result, out_value, (s32) op_result, (s32) (((u64) op_result) >> 0x20));
      op_result = FUN_0036d328((s32) op_result, (s32) (((u64) op_result) >> 0x20), status_value, call_result);
      object3->u64_8 = op_result;
      return frame.slot_44;
    }
    op_result = FUN_0036d2b0(value, value2, gen_data_004b27c8, gen_data_004b27cc);
    call_result = gen_data_004b27d4;
    status_value = gen_data_004b27d0;
    out_value = (u32) (((u64) op_result) >> 0x20);
    result = (u32) op_result;
    if (delta == 0x3ff921fb)
    {
      frame.slot_44 = 1;
      op_result = FUN_0036d2b0(result, out_value, gen_data_004b27d8, gen_data_004b27dc);
      call_result = gen_data_004b27e4;
      status_value = gen_data_004b27e0;
      result = (u32) (((u64) op_result) >> 0x20);
      computed = FUN_0036d2b0((s32) op_result, result, gen_data_004b27e0, gen_data_004b27e4);
      object3->u64_0 = computed;
      op_result = FUN_0036d2b0((s32) op_result, result, (s32) computed, (s32) (((u64) computed) >> 0x20));
      op_result = FUN_0036d2b0((s32) op_result, (s32) (((u64) op_result) >> 0x20), status_value, call_result);
      object3->u64_8 = op_result;
      return frame.slot_44;
    }
    frame.slot_44 = 1;
    op_result = FUN_0036d2b0(result, out_value, gen_data_004b27d0, gen_data_004b27d4);
    object3->u64_0 = op_result;
    op_result = FUN_0036d2b0(result, out_value, (s32) op_result, (s32) (((u64) op_result) >> 0x20));
    op_result = FUN_0036d2b0((s32) op_result, (s32) (((u64) op_result) >> 0x20), status_value, call_result);
    object3->u64_8 = op_result;
    return frame.slot_44;
  }
  offset = ((s32) delta) >> 0x14;
  if (0x413921fb < ((s32) delta))
  {
    if (0x7fefffff < ((s32) delta))
    {
      op_result = FUN_0036d2b0(value, value2, value, value2);
      object3->u64_0 = op_result;
      object3->u64_8 = op_result;
      return 0;
    }
    frame.slot_48 = offset + (-0x416);
    offset = delta + (frame.slot_48 * (-0x100000));
    do
    {
      result = FUN_0036ddc8(value, offset);
      op_result = FUN_0036dce0(result);
      object_ptr->u64_0 = op_result;
      op_result = FUN_0036d2b0(value, offset, (s32) op_result, (s32) (((u64) op_result) >> 0x20));
      frame.slot_60 = FUN_0036d394((s32) op_result, (s32) (((u64) op_result) >> 0x20), status_value, call_result);
      offset = (s32) (((u64) frame.slot_60) >> 0x20);
      value = (u32) frame.slot_60;
      object_ptr = ((void *) object_ptr) + 8;
    }
    while (((void *) object_ptr) != ((s32 *) (((u8 *) frame.slot_68) + 8)));
    offset = 3;
    while (1)
    {
      state = object_ptr->s32_0;
      aux_ptr = ((void *) object_ptr) + 4;
      object_ptr = ((void *) object_ptr) + (-8);
      state = FUN_0036d980(state, *aux_ptr, 0, 0);
      if (state != 0)
        break;
      offset = offset + (-1);
    }

    offset = fn_str_hbinaryreader_af8a_00368518(frame.slot_70, object3, frame.slot_48, offset, 2, gen_arru8_00492078);
    if (((s32) value2) < 0)
    {
      object3->u32_8 = object3->u32_8;
      object3->u32_c = object3->u32_c ^ 0x80000000;
      object3->u32_0 = object3->u32_0;
      object3->u32_4 = object3->u32_4 ^ 0x80000000;
      return -offset;
    }
    return offset;
  }
  op_result = FUN_0036a268(value, value2);
  status_value = (u32) (((u64) op_result) >> 0x20);
  computed = FUN_0036d394((s32) op_result, status_value, gen_data_004b27e8, gen_data_004b27ec);
  computed = FUN_0036d328((s32) computed, (s32) (((u64) computed) >> 0x20), gen_data_004b27f0, gen_data_004b27f4);
  frame.slot_44 = FUN_0036ddc8((s32) computed, (s32) (((u64) computed) >> 0x20));
  frame.slot_40 = FUN_0036dce0(frame.slot_44);
  computed = FUN_0036d394((s32) frame.slot_40, (s32) (((u64) frame.slot_40) >> 0x20), gen_data_004b27f8, gen_data_004b27fc);
  op_result = FUN_0036d328((s32) op_result, status_value, (s32) computed, (s32) (((u64) computed) >> 0x20));
  call_result = (u32) (((u64) op_result) >> 0x20);
  status_value = (u32) op_result;
  computed = FUN_0036d394((u32) frame.slot_40, (u32) GenLoadLE(&frame.slot_40, 4, 4), gen_data_004b27d0, gen_data_004b27d4);
  if ((0x1f < frame.slot_44) || (delta == (*((u32 *) (((u8 *) gen_arru32_0049217c) + (frame.slot_44 * 4))))))
  {
    response = FUN_0036d2b0(status_value, call_result, (s32) computed, (s32) (((u64) computed) >> 0x20));
    object3->u64_0 = response;
    if (((s32) (offset - ((((u32) (((u64) response) >> 0x20)) & 0x7fffffff) >> 0x14))) < 0x11)
      goto label_1;
    op_result = FUN_0036d394((u32) frame.slot_40, (u32) GenLoadLE(&frame.slot_40, 4, 4), gen_data_004b27d8, gen_data_004b27dc);
    result = (u32) (((u64) op_result) >> 0x20);
    frame.slot_50 = FUN_0036d2b0(status_value, call_result, (s32) op_result, result);
    computed = FUN_0036d394((u32) frame.slot_40, (u32) GenLoadLE(&frame.slot_40, 4, 4), gen_data_004b27e0, gen_data_004b27e4);
    response = FUN_0036d2b0(status_value, call_result, (u32) frame.slot_50, (u32) GenLoadLE(&frame.slot_50, 4, 4));
    op_result = FUN_0036d2b0((s32) response, (s32) (((u64) response) >> 0x20), (s32) op_result, result);
    computed = FUN_0036d2b0((s32) computed, (s32) (((u64) computed) >> 0x20), (s32) op_result, (s32) (((u64) op_result) >> 0x20));
    response = FUN_0036d2b0((u32) frame.slot_50, (u32) GenLoadLE(&frame.slot_50, 4, 4), (s32) computed, (s32) (((u64) computed) >> 0x20));
    object3->u64_0 = response;
    op_result = frame.slot_50;
    if (((s32) (offset - ((((u32) (((u64) response) >> 0x20)) & 0x7fffffff) >> 0x14))) < 0x32)
      goto label_1;
    computed = FUN_0036d394((u32) frame.slot_40, (u32) GenLoadLE(&frame.slot_40, 4, 4), gen_data_004b2800, gen_data_004b2804);
    status_value = (u32) (((u64) computed) >> 0x20);
    op_result = FUN_0036d2b0((u32) frame.slot_50, (u32) GenLoadLE(&frame.slot_50, 4, 4), (s32) computed, status_value);
    response = FUN_0036d394((u32) frame.slot_40, (u32) GenLoadLE(&frame.slot_40, 4, 4), gen_data_004b2808, gen_data_004b280c);
    outcome = FUN_0036d2b0((u32) frame.slot_50, (u32) GenLoadLE(&frame.slot_50, 4, 4), (s32) op_result, (s32) (((u64) op_result) >> 0x20));
    computed = FUN_0036d2b0((s32) outcome, (s32) (((u64) outcome) >> 0x20), (s32) computed, status_value);
    computed = FUN_0036d2b0((s32) response, (s32) (((u64) response) >> 0x20), (s32) computed, (s32) (((u64) computed) >> 0x20));
  }
  response = FUN_0036d2b0((s32) op_result, (s32) (((u64) op_result) >> 0x20), (s32) computed, (s32) (((u64) computed) >> 0x20));
  object3->u64_0 = response;
  label_1:
  status_value = object3->u32_0;

  return_value = object3->u32_4;
  op_result = FUN_0036d2b0((s32) op_result, (s32) (((u64) op_result) >> 0x20), status_value, return_value);
  op_result = FUN_0036d2b0((s32) op_result, (s32) (((u64) op_result) >> 0x20), (s32) computed, (s32) (((u64) computed) >> 0x20));
  object3->u64_8 = op_result;
  if (((s32) value2) < 0)
  {
    frame.slot_44 = -frame.slot_44;
    object3->s32_8 = (s32) op_result;
    object3->u32_c = ((u32) (((u64) op_result) >> 0x20)) ^ 0x80000000;
    object3->u32_0 = status_value;
    object3->u32_4 = return_value ^ 0x80000000;
  }
  return frame.slot_44;
}
