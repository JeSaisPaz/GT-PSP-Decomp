/* GT PSP EBOOT 0x002981c0 - leaf helper */
#include "r5_up82.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u8 *r5_up82_002981c0(u8 *source_object, GenObj_up82_arg1_cde8df *source, GenObj_up82_arg2_27963f *target_object, GenObj_up82_arg3_682b06 *owner_object, u32 input, u32 target, u32 payload)
{
  GenFrame_002981c0 frame;
  u32 outcome;
  s32 byte_position;
  GenObj_up82_002981c0_tmp3 *node;
  callee_00272aa0(source_object);
  if (GT_LOAD_P(GenObj_up82_002981c0_tmp3, target_object->f_0) != 0)
  {
    node = GT_LOAD_P(void, GT_LOAD_P(GenObj_up82_002981c0_tmp3, target_object->f_0)->f_30_ptr1);
    if (node == 0)
    {
      callee_c7890d_00257b7c(gen_str_004ae580);
      byte_position = 0;
    }
    else
    {
      byte_position = node->f_1c;
    }
    if (((node->f_20 - byte_position) >> 2) != 0)
    {
      node = (void *) GT_LOAD_P(void, owner_object->f_0_ptr);
      if (node == 0)
      {
        callee_c7890d_00257b7c(gen_str_004ae570);
      }
      node = callee_00277dbc(node);
      if (node == 0)
      {
        node = (void *) GT_LOAD_P(void, owner_object->f_0_ptr);
        if (node == 0)
        {
          callee_c7890d_00257b7c(gen_str_004ae570);
          outcome = source->f_34;
        }
        else
        {
          outcome = source->f_34;
        }
        callee_00277e18(node, outcome);
        node = GT_LOAD_P(GenObj_up82_002981c0_tmp3, target_object->f_0);
      }
      else
      {
        node = GT_LOAD_P(GenObj_up82_002981c0_tmp3, target_object->f_0);
      }
      if (node == 0)
      {
        callee_c7890d_00257b7c(gen_str_004ae588);
        byte_position = owner_object->f_0;
      }
      else
      {
        byte_position = owner_object->f_0;
      }
      callee_0028cbf4(node, byte_position);
      callee_0025eab8(frame.f_3c);
      if (frame.f_3c[0] == 0)
      {
        callee_14d76a_00257b7c(gen_str_004ae590, 0);
      }
      callee_00260008(&frame.f_40, frame.f_3c[0], target_object, input, target, payload);
      if (((void *) source_object) != (&frame.f_40))
      {
        callee_a4acde_00257ad8(source_object, frame.f_40);
      }
      callee_3403e7_002579ec(&frame.f_40);
      callee_5725f3_002579ec(frame.f_3c);
    }
  }
  return source_object;
}
