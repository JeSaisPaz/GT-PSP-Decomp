/* GT PSP EBOOT 0x002763d4 - leaf helper */
#include "r5_up46.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up46_002763d4(GenObj_up46_arg0_80de10 *source, GenObj_up46_arg1_bfb041 *input)
{
  GenFrame_002763d4 frame;
  GenObj_up46_002763d4_tmp *node;
  GenObj_up46_002763d4_tmp2 *next_node;
  u8 *map_ptr;
  void *data_ptr;
  if ((input != 0) && (GT_LOAD_P(GenObj_up46_002763d4_tmp, input->f_10) != 0))
  {
    node = callee_00257c20(0x240, 4);
    GT_STORE_P(node->f_c , &node->f_4);
    GT_STORE_P(node->f_10 , &node->f_4);
    node->f_14_u32 = 0;
    node->f_4 = 0;
    node->f_8 = 0;
    GT_STORE_P(source->f_10_ptr3 , (void *) node);
    node = GT_LOAD_P(void, GT_LOAD_P(GenObj_up46_002763d4_tmp, input->f_10)->f_c_ptr1);
    if (((void *) node) != ((void *) (((u8 *) GT_LOAD_P(GenObj_up46_002763d4_tmp, input->f_10)) + 16)))
    {
      do
      {
        data_ptr = &node->f_10_ptr1;
        if (node->f_14 == 0)
        {
          map_ptr = (u8 *) GT_LOAD_P(void, source->f_10_ptr3);
          next_node = callee_00421af4(map_ptr, data_ptr);
          if ((((void *) (map_ptr + 4)) == ((void *) next_node)) || (GT_LOAD_P(u8, node->f_10_ptr1) < ((u8 *) GT_LOAD_P(void, next_node->f_10))))
          {
            callee_00272aa0(frame.f_50);
            callee_0026572c(frame.f_40, data_ptr);
            callee_00272abc(frame.f_3c, frame.f_50);
            next_node = callee_00421e64(map_ptr, next_node, frame.f_40);
            callee_002579ec(frame.f_3c);
            callee_00265d68(frame.f_40);
            callee_002579ec(frame.f_50);
          }
          callee_00272aa0(&frame.f_48);
          if ((((void *) next_node) + 0x14) != (&frame.f_48))
          {
            callee_a4acde_00257ad8(((void *) next_node) + 0x14, frame.f_48);
          }
          callee_002579ec(&frame.f_48);
        }
        else
        {
          map_ptr = (u8 *) GT_LOAD_P(void, source->f_10_ptr3);
          next_node = callee_00421af4(map_ptr, data_ptr);
          if ((((void *) next_node) == ((void *) (map_ptr + 4))) || (GT_LOAD_P(u8, node->f_10_ptr1) < ((u8 *) GT_LOAD_P(void, next_node->f_10))))
          {
            callee_00272aa0(frame.f_4c);
            callee_0026572c(frame.f_38, data_ptr);
            callee_00272abc(frame.f_34, frame.f_4c);
            next_node = callee_00421e64(map_ptr, next_node, frame.f_38);
            callee_002579ec(frame.f_34);
            callee_00265d68(frame.f_38);
            callee_002579ec(frame.f_4c);
          }
          data_ptr = (void *) GT_LOAD_P(void, node->f_14_ptr);
          if (data_ptr == 0)
          {
            callee_00257b7c(gen_str_004ace38);
          }
          callee_00273444(&frame.f_44, data_ptr);
          if ((((void *) next_node) + 0x14) != (&frame.f_44))
          {
            callee_a4acde_00257ad8((void *) (((u8 *) next_node) + 0x14), frame.f_44);
          }
          callee_002579ec(&frame.f_44);
        }
        node = callee_0035b100(node);
      }
      while (((void *) node) != ((void *) (((u8 *) GT_LOAD_P(GenObj_up46_002763d4_tmp, input->f_10)) + 16)));
    }
  }
  return;
}
