/* GT PSP EBOOT 0x0028a20c - leaf helper */
#include "r5_up38.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up38_0028a20c(GenObj_up38_arg0_53f4e1 *source)
{
  GenFrame_0028a20c frame;
  void *data_ptr;
  GenObj_up38_0028a20c_tmp2 *node;
  GT_PTR32(void) *frame_ptr;
  GenObj_up38_0028a20c_tmp2 *next_node;
  u8 * volatile null_base;
  u8 * volatile slot_chk;
  data_ptr = callee_583cf8_00257c20(0x34, 4);
  callee_0028cfe4(data_ptr, 0xc);
  GT_STORE_P(frame.f_4c , data_ptr);
  callee_062420_00272ab4(frame.f_3c, &frame.f_4c);
  next_node = callee_583cf8_00257c20(0xc, 4);
  slot_chk = ((u8 *) next_node) + 8;
  if (slot_chk != 0)
  {
    callee_0028c480(&next_node->f_8, frame.f_3c);
  }
  callee_7897d4_00358078((s32 *) next_node, ((u8 *) source) + 0x28);
  if (((void *) (&source->f_30)) == ((void *) (((u8 *) GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_1, source->f_2c)) + 8)))
  {
    node = GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_30);
  }
  else
  {
    callee_a4acde_00257ad8(&source->f_30, GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_1, source->f_2c)->f_8);
    node = GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_30);
  }
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
  }
  frame.f_38 = 0;
  frame.f_34 = 0;
  frame.f_30 = 0;
  if ((((void *) node) + 0x24) != (&frame.f_38))
  {
    callee_0042754c(((void *) node) + 0x24, &frame.f_38);
  }
  callee_00426e8c(frame.f_38, frame.f_34, frame.f_4f);
  if (frame.f_38 != 0)
  {
    callee_8d52c2_00257c54(frame.f_38, ((frame.f_30 - frame.f_38) >> 2) << 2, 4);
  }
  if (GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_30) == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
    next_node = GT_LOAD_P(void, ((GenObj_up38_0028a20c_tmp2 *) 0)->f_30_ptr1);
  }
  else
  {
    next_node = GT_LOAD_P(void, GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_30)->f_30_ptr1);
  }
  if (next_node == 0)
  {
    callee_00257b7c(gen_str_004adcc8);
    null_base = 0;
    *((volatile s32 *) (void *) (null_base + 0x14)) = 0;
  }
  else
  {
    next_node->f_14 = 0;
  }
  if (GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_30) == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
    next_node = GT_LOAD_P(void, ((GenObj_up38_0028a20c_tmp2 *) 0)->f_30_ptr1);
  }
  else
  {
    next_node = GT_LOAD_P(void, GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_30)->f_30_ptr1);
  }
  if (next_node == 0)
  {
    callee_00257b7c(gen_str_004adcc8);
    null_base = 0;
    *((volatile s32 *) (void *) (null_base + 0x10)) = 0;
  }
  else
  {
    next_node->f_10 = 0;
  }
  node = GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_30);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
  }
  callee_00299d14(&frame.f_44);
  if (frame.f_44 == 0)
  {
    callee_00257b7c(gen_str_004add6c);
  }
  callee_00298d70(&frame.f_40, frame.f_44, (s32 *) (void *) (((u8 *) source) + 0x74));
  node = GT_LOAD_P(GenObj_up38_0028a20c_tmp2, node->f_30);
  if (node == 0)
  {
    callee_00257b7c(gen_str_004adcc8);
  }
  callee_003815e0((s32 *) (void *) (((u8 *) node) + 0x28), &frame.f_40);
  if (((GT_LOAD_P(u8, frame.f_40) + (-0xc)) != gen_arru8_00570fd0) && (callee_311373_0035c804((s32 *) (void *) (GT_LOAD_P(u8, frame.f_40) + (-4)), -1) < 1))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_40) + (-0xc), &frame.f_50);
  }
  callee_5725f3_002579ec(&frame.f_44);
  GT_STORE_P(frame.f_48 , (GenObj_up38_GenObjNest_0028a20c_3 *) callee_0035e344(0x24));
  GT_STORE_P(GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)->f_10_ptr , (void *) (((u8 *) GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)) + 4));
  GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)->f_21 = 1;
  GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)->f_14 = 0;
  GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)->f_4 = 0;
  GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)->f_8 = 0;
  GT_STORE_P(*((GT_PTR32(void) *) (void *) (((u8 *) GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)) + 0xc)), (void *) (((u8 *) GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)) + 4));
  *((u32 *) (void *) (((u8 *) GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)) + 0x18)) = 0;
  *((u32 *) (void *) (((u8 *) GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)) + 0x1c)) = 0;
  *((u8 *) (void *) (((u8 *) GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48)) + 0x20)) = 0;
  frame_ptr = (GT_PTR32(void) *) (void *) GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_48);
  if (((void *) frame_ptr) == GT_LOAD_P(void, source->f_4c))
  {
    callee_00426be4((s32 *) (void *) (((u8 *) source) + 0x44), GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_48), &frame.f_48);
  }
  else
  {
    next_node = 0;
    if (frame_ptr != 0)
    {
      GT_STORE_P(*frame_ptr, (void *) GT_LOAD_P(GenObj_up38_GenObjNest_0028a20c_3, frame.f_48));
      node = GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_48);
    }
    GT_STORE_P(source->f_48_ptr1 , (void *) (((u8 *) node) + 4));
  }
  source->f_50 = *((u32 *) (void *) (((u8 *) GT_LOAD_P(GenObj_up38_0028a20c_tmp2, source->f_48)) + (-4)));
  next_node = callee_583cf8_00257c20(0xc, 4);
  slot_chk = ((u8 *) next_node) + 8;
  if (slot_chk != 0)
  {
    next_node->f_8 = source->f_50;
  }
  callee_7897d4_00358078((s32 *) next_node, ((GenObj_up38_arg0_53f4e1 *) ((void *) source + 0x54)));
  next_node = callee_583cf8_00257c20(0xc, 4);
  slot_chk = ((u8 *) next_node) + 8;
  if (slot_chk != 0)
  {
    next_node->f_8 = 0;
  }
  callee_7897d4_00358078((s32 *) next_node, ((GenObj_up38_arg0_53f4e1 *) ((void *) source + 0x5c)));
  next_node = callee_583cf8_00257c20(0xc, 4);
  slot_chk = ((u8 *) next_node) + 8;
  if (slot_chk != 0)
  {
    next_node->f_8 = 0;
  }
  callee_7897d4_00358078((s32 *) next_node, ((GenObj_up38_arg0_53f4e1 *) ((void *) source + 0x64)));
  return callee_3403e7_002579ec(frame.f_3c);
}
