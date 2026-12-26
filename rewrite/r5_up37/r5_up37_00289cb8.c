/* GT PSP EBOOT 0x00289cb8 - leaf helper */
#include "r5_up37.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up37_00289cb8(GenObj_up37_arg0_0bb603 *source, GenObj_up37_arg1_682b06 *source_object)
{
  GenFrame_00289cb8 frame;
  void *data_ptr;
  u32 *frame_ptr;
  GenObj_up37_00289cb8_tmp2 *node;
  u32 status;
  u32 lock_status;
  void *object_ptr;
  if (source_object->f_0 != 0)
  {
    object_ptr = &source->f_74;
    callee_00384f44(&frame.f_34, object_ptr);
    node = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
    if (node == 0)
    {
      callee_14d76a_00257b7c(gen_str_004adc98, 0x10);
    }
    callee_003815e0(object_ptr, ((void *) node) + 0x10);
    lock_status = *((u32 *) ((void *) (((u8 *) GT_LOAD_P(GenObj_up37_00289cb8_tmp2, source->f_74)) + (-0xc))));
    frame.f_30 = lock_status;
    status = *((u32 *) (((GenObj_up37_00289cb8_tmp2 *) ((void *) GT_LOAD_P(GenObj_up37_00289cb8_tmp2, frame.f_34) + (-0xc)))));
    frame_ptr = frame.f_2c;
    if (lock_status <= status)
    {
      frame_ptr = &frame.f_30;
    }
    frame.f_2c[0] = status;
    node = callee_00332170(GT_LOAD_P(GenObj_up37_00289cb8_tmp2, source->f_74), GT_LOAD_P(GenObj_up37_00289cb8_tmp2, frame.f_34), *frame_ptr);
    if ((node != 0) || (lock_status != status))
    {
      callee_00299d14(&frame.f_3c);
      if (frame.f_3c == 0)
      {
        callee_c7890d_00257b7c(gen_str_004add6c);
      }
      callee_00298d70(&frame.f_38, frame.f_3c, object_ptr);
      data_ptr = callee_00263270(&frame.f_38);
      callee_00288628(source, data_ptr);
      if ((((void *) (((GenObj_up37_00289cb8_tmp2 *) ((void *) GT_LOAD_P(GenObj_up37_00289cb8_tmp2, frame.f_38) + (-0xc))))) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(((GenObj_up37_00289cb8_tmp2 *) ((void *) GT_LOAD_P(GenObj_up37_00289cb8_tmp2, frame.f_38) + (-4))), 0xffffffff) < 1)))
      {
        callee_0038142c(((GenObj_up37_00289cb8_tmp2 *) ((void *) GT_LOAD_P(GenObj_up37_00289cb8_tmp2, frame.f_38) + (-0xc))), frame.f_3f);
      }
      callee_5725f3_002579ec(&frame.f_3c);
    }
    node = (void *) GT_LOAD_P(void, source_object->f_0_ptr);
    if (node == 0)
    {
      callee_c7890d_00257b7c(gen_str_004adc98);
    }
    source->f_78 = node->f_14;
    if ((((void *) (((GenObj_up37_00289cb8_tmp2 *) ((void *) GT_LOAD_P(GenObj_up37_00289cb8_tmp2, frame.f_34) + (-0xc))))) != gen_arru8_00570fd0) && ((gt_xadd_0035c804(((GenObj_up37_00289cb8_tmp2 *) ((void *) GT_LOAD_P(GenObj_up37_00289cb8_tmp2, frame.f_34) + (-4))), 0xffffffff) < 1)))
    {
      callee_0038142c(((GenObj_up37_00289cb8_tmp2 *) ((void *) GT_LOAD_P(GenObj_up37_00289cb8_tmp2, frame.f_34) + (-0xc))), &frame.f_40);
    }
  }
  return;
}
