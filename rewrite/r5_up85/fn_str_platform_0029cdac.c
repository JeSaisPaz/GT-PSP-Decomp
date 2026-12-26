/* GT PSP EBOOT 0x0029cdac - leaf helper */
#include "r5_up85.h"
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

s32 *fn_str_platform_0029cdac(s32 *source_object)
{
  GenFrame_0029cdac frame;
  void *data_ptr;
  GenObj_up85_0029cdac_ptr *node;
  s32 status;
  s32 outcome;
  u32 computed;
  s32 lock_status;
  callee_00299d14(&frame.f_34);
  data_ptr = callee_00257c20(0x38, 4);
  callee_0027a914(data_ptr, gen_arru8_004f2f38);
  GT_STORE_P(frame.f_68 , data_ptr);
  callee_e7f6ce_00272ab4(source_object, &frame.f_68);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  outcome = frame.f_34;
  if (frame.f_34 == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae944);
  }
  callee_00297b40(frame.f_38, outcome);
  callee_0042c55c(status, gen_arru8_004f3054, frame.f_38);
  callee_3403e7_002579ec(frame.f_38);
  lock_status = *source_object;
  status = frame.f_34;
  if (lock_status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
    status = frame.f_34;
  }
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae944);
  }
  callee_00297b98(frame.f_3c, status);
  callee_0042c55c(lock_status, gen_arru8_004f2ff0, frame.f_3c);
  callee_3403e7_002579ec(frame.f_3c);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_fedb89_00381eb8(&frame.f_44, gen_arru8_004ae94c, frame.f_6b);
  callee_002692d4(frame.f_40, &frame.f_44);
  callee_0042c62c(status, gen_str_004ae950, frame.f_40);
  callee_3403e7_002579ec(frame.f_40);
  if ((GT_LOAD_P(u8, frame.f_44) + (-0xc)) == gen_arru8_00570fd0)
  {
    status = *source_object;
  }
  else
  {
    status = callee_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff);
    if (status < 1)
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_6d);
      status = *source_object;
    }
    else
    {
      status = *source_object;
    }
  }
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_fedb89_00381eb8(&frame.f_4c, gen_str_004ae95c, &frame.f_6c);
  callee_002692d4(frame.f_48, &frame.f_4c);
  callee_0042c62c(status, gen_str_004ae968, frame.f_48);
  callee_3403e7_002579ec(frame.f_48);
  if (((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_6e);
  }
  callee_fedb89_00381eb8(&frame.f_50, gen_arru8_004ae970, &frame.f_6f);
  callee_002692d4(frame.f_30, &frame.f_50);
  if ((GT_LOAD_P(u8, frame.f_50) + (-0xc)) == gen_arru8_00570fd0)
  {
    status = *source_object;
  }
  else
  {
    status = callee_0035c804(GT_LOAD_P(u8, frame.f_50) + (-4), 0xffffffff);
    if (status < 1)
    {
      callee_0038142c(GT_LOAD_P(u8, frame.f_50) + (-0xc), &frame.f_70);
      status = *source_object;
    }
    else
    {
      status = *source_object;
    }
  }
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00268358(frame.f_54, frame.f_30);
  callee_0042c62c(status, gen_arru8_004ae974, frame.f_54);
  callee_3403e7_002579ec(frame.f_54);
  if ((gen_u8_004fb708 == '\0') && ((status = callee_0036041c(gen_arrs8_004fb708), status != 0)))
  {
    gen_data_004fb710 = callee_00294330();
    gen_data_004fb714 = callee_00293338();
    gen_data_004fb718 = callee_00291a28();
    gen_data_004fb71c = callee_00290454();
    gen_data_004fb720 = callee_0028e19c();
    gen_data_004fb724 = callee_002867f4();
    gen_data_004fb728 = callee_002858c8();
    gen_data_004fb72c = callee_00283684();
    gen_data_004fb730 = callee_00282d80();
    gen_data_004fb734 = callee_00281448();
    gen_data_004fb738 = callee_0027ea5c();
    gen_data_004fb73c = callee_0027ced0();
    gen_data_004fb740 = callee_00277c7c();
    gen_data_004fb744 = callee_00272a94();
    gen_data_004fb748 = callee_002afd48();
    gen_data_004fb74c = callee_0026ecb4();
    gen_data_004fb750 = callee_00267f34();
    gen_data_004fb754 = callee_00266ca8();
    gen_data_004fb758 = callee_00265514();
    gen_data_004fb75c = callee_0025d578();
    gen_data_004fb760 = callee_002ad2f8();
    gen_data_004fb764 = callee_0025b374();
    gen_data_004fb768 = callee_0025970c();
    gen_data_004fb76c = callee_002abb74();
    gen_data_004fb770 = callee_00256484();
    gen_data_004fb774 = callee_002a8464();
    gen_data_004fb778 = callee_00255fbc();
    gen_data_004fb77c = callee_00255af4();
    gen_data_004fb780 = callee_00255630();
    gen_data_004fb784 = callee_00255160();
    gen_data_004fb788 = callee_002548cc();
    gen_data_004fb78c = callee_00251878();
    gen_data_004fb790 = callee_00251140();
    gen_data_004fb794 = callee_0024f074();
    gen_data_004fb798 = callee_002a7f9c();
    gen_data_004fb79c = callee_0024e158();
    gen_data_004fb7a0 = callee_0024dc88();
    gen_data_004fb7a4 = callee_002a7ad4();
    callee_00360494(gen_arru8_004fb708);
  }
  if (gen_data_004fb710 != 0)
  {
    status = *source_object;
    node = (void *) gen_arru32_004fb710;
    while (1)
    {
      if (status == 0)
      {
        callee_c7890d_00257b7c(gen_str_004ae93c);
      }
      callee_00278c30(status, node->f_0);
      if (node->f_4 == 0)
        break;
      status = *source_object;
      node = (void *) (&node->f_4);
    }

  }
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  computed = callee_00290454();
  callee_00278ad4(status, gen_str_004ae97c, computed);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_002b29b0(frame.f_58);
  callee_00278e50(status, frame.f_58);
  callee_3403e7_002579ec(frame.f_58);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_0029f0ec(frame.f_5c);
  callee_00278e50(status, frame.f_5c);
  callee_3403e7_002579ec(frame.f_5c);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_002a1944(frame.f_60);
  callee_00278e50(status, frame.f_60);
  callee_3403e7_002579ec(frame.f_60);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_002a2d68(frame.f_64);
  callee_00278e50(status, frame.f_64);
  callee_3403e7_002579ec(frame.f_64);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_003e2154(status, gen_str_004ae988, 0, gen_code_0029cc74);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_003e2154(status, gen_str_004ae99c, 0, gen_code_0029cc7c);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_003e2154(status, gen_str_004ae9b0, 0, gen_code_0029cc84);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00382fb0(status, gen_str_004ae9c4, gen_code_0029cc8c);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00382fb0(status, gen_str_004ae9dc, gen_code_0029cc94);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00382fb0(status, gen_str_004ae9f4, gen_code_0029cc9c);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00382fb0(status, gen_str_004aea04, gen_code_0029cca4);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00382fb0(status, gen_str_004aea14, gen_code_0029d7f8);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00382fb0(status, gen_arru8_004aea20, gen_code_0029ccac);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00382fb0(status, gen_arru8_004aea28, gen_code_0029cd0c);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00382fb0(status, gen_str_004aea30, gen_code_0029cd94);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae93c);
  }
  callee_00382fb0(status, gen_str_004aea38, gen_code_0029d5c0);
  callee_3403e7_002579ec(frame.f_30);
  callee_5725f3_002579ec(&frame.f_34);
  return source_object;
}
