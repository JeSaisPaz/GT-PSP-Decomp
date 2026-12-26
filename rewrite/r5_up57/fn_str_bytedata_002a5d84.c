/* GT PSP EBOOT 0x002a5d84 - leaf helper */
#include "r5_up57.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void fn_str_bytedata_002a5d84(s32 source)
{
  GenFrame_002a5d84 frame;
  GenObj_up57_002a5d84_ptr *node;
  GenObj_up57_002a5d84_ptr2 *next_node;
  s32 status;
  s32 lock_status;
  s32 match_status;
  s32 lookup_status;
  s32 branch_status;
  s32 check_status;
  s32 action_status;
  s32 pending_status;
  s32 pending_statusa;
  s32 pending_statusb;
  s32 pending_statusc;
  callee_002a57d4(source);
  source = source + 8;
  callee_fedb89_00381eb8(frame.f_20, GT_LOAD_P(void, gen_ptr_004db804), frame.f_4b);
  node = callee_a25a22_0042f8d4(source, frame.f_20);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d13a8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((void *) (((GenObj_up57_002a5d84_ptr *) ((void *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_20[0]) + (-0xc))))) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804(((GenObj_up57_002a5d84_ptr *) ((void *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_20[0]) + (-4))), 0xffffffff), status < 1)))
  {
    callee_0038142c(((GenObj_up57_002a5d84_ptr *) ((void *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_20[0]) + (-0xc))), &frame.f_56);
  }
  callee_fedb89_00381eb8(&frame.f_24, GT_LOAD_P(void, gen_ptr_004db7fc), &frame.f_4c);
  node = callee_a25a22_0042f8d4(source, &frame.f_24);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d13e8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_24)) - 0xc))) != gen_arru8_00570fd0) && ((lock_status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_24)) - 4), 0xffffffff), lock_status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_24)) - 0xc), &frame.f_57);
  }
  callee_fedb89_00381eb8(&frame.f_28, GT_LOAD_P(void, gen_ptr_004db7f8), &frame.f_4d);
  node = callee_a25a22_0042f8d4(source, &frame.f_28);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1408);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_28)) - 0xc))) != gen_arru8_00570fd0) && ((match_status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_28)) - 4), 0xffffffff), match_status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_28)) - 0xc), &frame.f_58);
  }
  callee_fedb89_00381eb8(&frame.f_2c, GT_LOAD_P(void, gen_ptr_004db7f4), &frame.f_4e);
  node = callee_a25a22_0042f8d4(source, &frame.f_2c);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1428);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_2c)) - 0xc))) != gen_arru8_00570fd0) && ((lookup_status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_2c)) - 4), 0xffffffff), lookup_status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_2c)) - 0xc), &frame.f_59);
  }
  callee_fedb89_00381eb8(&frame.f_30, GT_LOAD_P(void, gen_ptr_004db7f0), &frame.f_4f);
  node = callee_a25a22_0042f8d4(source, &frame.f_30);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1448);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_30)) - 0xc))) != gen_arru8_00570fd0) && ((branch_status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_30)) - 4), 0xffffffff), branch_status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_30)) - 0xc), &frame.f_5a);
  }
  callee_fedb89_00381eb8(&frame.f_34, GT_LOAD_P(void, gen_ptr_004db7dc), &frame.f_50);
  node = callee_a25a22_0042f8d4(source, &frame.f_34);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d14e8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_34)) - 0xc))) != gen_arru8_00570fd0) && ((check_status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_34)) - 4), 0xffffffff), check_status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_34)) - 0xc), &frame.f_5b);
  }
  callee_fedb89_00381eb8(&frame.f_38, GT_LOAD_P(void, gen_ptr_004db7d4), &frame.f_51);
  node = callee_a25a22_0042f8d4(source, &frame.f_38);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1528);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_38)) - 0xc))) != gen_arru8_00570fd0) && ((action_status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_38)) - 4), 0xffffffff), action_status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_38)) - 0xc), &frame.f_5c);
  }
  callee_fedb89_00381eb8(&frame.f_3c, GT_LOAD_P(void, gen_ptr_004db7d0), &frame.f_52);
  node = callee_a25a22_0042f8d4(source, &frame.f_3c);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1548);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_3c)) - 0xc))) != gen_arru8_00570fd0) && ((pending_status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_3c)) - 4), 0xffffffff), pending_status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a5d84_ptr, frame.f_3c)) - 0xc), &frame.f_5d);
  }
  callee_fedb89_00381eb8(&frame.f_40, GT_LOAD_P(void, gen_ptr_004db7cc), &frame.f_53);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_40);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1568);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_40)) - 0xc)) != gen_arru8_00570fd0) && ((pending_statusa = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_40)) - 4), 0xffffffff), pending_statusa < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_40)) - 0xc), &frame.f_5e);
  }
  callee_fedb89_00381eb8(&frame.f_44, GT_LOAD_P(void, gen_ptr_004db7c8), &frame.f_54);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_44);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d15c8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_44)) - 0xc)) != gen_arru8_00570fd0) && ((pending_statusb = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_44)) - 4), 0xffffffff), pending_statusb < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_44)) - 0xc), &frame.f_5f);
  }
  callee_fedb89_00381eb8(&frame.f_48, GT_LOAD_P(void, gen_ptr_004db7c4), &frame.f_55);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_48);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d15a8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr1 , next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_48)) - 0xc)) != gen_arru8_00570fd0) && ((pending_statusc = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_48)) - 4), 0xffffffff), pending_statusc < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_48)) - 0xc), &frame.f_60);
  }
  return;
}
