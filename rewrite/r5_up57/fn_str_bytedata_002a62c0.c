/* GT PSP EBOOT 0x002a62c0 - leaf helper */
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

void fn_str_bytedata_002a62c0(s32 source)
{
  GenFrame_002a62c0 frame;
  GenObj_up57_002a62c0_ptr *node;
  GenObj_up57_002a62c0_ptr2 *next_node;
  s32 status;
  GenObj_up57_002a62c0_ptr3 *list_node;
  u32 outcome;
  u32 byte_position;
  callee_002a57d4(source);
  source = source + 8;
  callee_fedb89_00381eb8(frame.f_38, GT_LOAD_P(void, gen_ptr_004db804), &frame.f_7d);
  node = callee_a25a22_0042f8d4(source, frame.f_38);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d13a8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_38[0])) - 0xc))) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_38[0])) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_38[0])) - 0xc), &frame.f_8f);
  }
  callee_fedb89_00381eb8(&frame.f_3c, GT_LOAD_P(void, gen_ptr_004db800), &frame.f_7e);
  node = callee_a25a22_0042f8d4(source, &frame.f_3c);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d13c8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_3c)) - 0xc))) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_3c)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_3c)) - 0xc), &frame.f_90);
  }
  callee_fedb89_00381eb8(&frame.f_40, GT_LOAD_P(void, gen_ptr_004db7fc), &frame.f_7f);
  node = callee_a25a22_0042f8d4(source, &frame.f_40);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d13e8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_40)) - 0xc))) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_40)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_40)) - 0xc), &frame.f_91);
  }
  callee_fedb89_00381eb8(&frame.f_44, GT_LOAD_P(void, gen_ptr_004db7f8), &frame.f_80);
  node = callee_a25a22_0042f8d4(source, &frame.f_44);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1408);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_44)) - 0xc))) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_44)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_44)) - 0xc), &frame.f_92);
  }
  callee_fedb89_00381eb8(&frame.f_48, GT_LOAD_P(void, gen_ptr_004db7f4), &frame.f_81);
  node = callee_a25a22_0042f8d4(source, &frame.f_48);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1428);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_48)) - 0xc))) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_48)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_48)) - 0xc), &frame.f_93);
  }
  callee_fedb89_00381eb8(&frame.f_4c, GT_LOAD_P(void, gen_ptr_004db7f0), &frame.f_82);
  node = callee_a25a22_0042f8d4(source, &frame.f_4c);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1448);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_4c)) - 0xc))) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_4c)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_4c)) - 0xc), &frame.f_94);
  }
  callee_fedb89_00381eb8(&frame.f_50, GT_LOAD_P(void, gen_ptr_004db7ec), &frame.f_83);
  node = callee_a25a22_0042f8d4(source, &frame.f_50);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1468);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_50)) - 0xc))) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_50)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_50)) - 0xc), &frame.f_95);
  }
  callee_fedb89_00381eb8(&frame.f_54, GT_LOAD_P(void, gen_ptr_004db7e8), &frame.f_84);
  node = callee_a25a22_0042f8d4(source, &frame.f_54);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1488);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((void *) ((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_54)) - 0xc))) != gen_arru8_00570fd0) && ((status = callee_fd4175_0035c804((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_54)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(GenObj_up57_002a62c0_ptr, frame.f_54)) - 0xc), &frame.f_96);
  }
  callee_fedb89_00381eb8(&frame.f_58, GT_LOAD_P(void, gen_ptr_004db7e4), &frame.f_85);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_58);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d14a8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_58)) - 0xc)) != gen_arru8_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_58)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_58)) - 0xc), &frame.f_97);
  }
  callee_fedb89_00381eb8(&frame.f_5c, GT_LOAD_P(void, gen_ptr_004db7e0), &frame.f_86);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_5c);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d14c8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_5c)) - 0xc)) != gen_arru8_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_5c)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_5c)) - 0xc), &frame.f_98);
  }
  callee_fedb89_00381eb8(&frame.f_60, GT_LOAD_P(void, gen_ptr_004db7dc), &frame.f_87);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_60);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d14e8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_60)) - 0xc)) != gen_arru8_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_60)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_60)) - 0xc), &frame.f_99);
  }
  callee_fedb89_00381eb8(&frame.f_64, GT_LOAD_P(void, gen_ptr_004db7d8), &frame.f_88);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_64);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1508);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_64)) - 0xc)) != gen_arru8_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_64)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_64)) - 0xc), &frame.f_9a);
  }
  callee_fedb89_00381eb8(&frame.f_68, GT_LOAD_P(void, gen_ptr_004db7d4), &frame.f_89);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_68);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1528);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_68)) - 0xc)) != gen_arru8_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_68)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_68)) - 0xc), &frame.f_9b);
  }
  callee_fedb89_00381eb8(&frame.f_6c, GT_LOAD_P(void, gen_ptr_004db7d0), &frame.f_8a);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_6c);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1548);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_6c)) - 0xc)) != gen_arru8_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_6c)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_6c)) - 0xc), &frame.f_9c);
  }
  callee_fedb89_00381eb8(&frame.f_70, GT_LOAD_P(void, gen_ptr_004db7cc), &frame.f_8b);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_70);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1568);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_70)) - 0xc)) != gen_arru8_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_70)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_70)) - 0xc), &frame.f_9d);
  }
  callee_fedb89_00381eb8(&frame.f_74, GT_LOAD_P(void, gen_ptr_004db7c8), &frame.f_8c);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_74);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d1588);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_74)) - 0xc)) != gen_arru8_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_74)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_74)) - 0xc), &frame.f_9e);
  }
  callee_fedb89_00381eb8(&frame.f_78, GT_LOAD_P(void, gen_ptr_004db7c4), &frame.f_8d);
  node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_78);
  next_node = callee_0035e344(8);
  GT_STORE_P(next_node->f_0 , gen_tbl_004d15a8);
  next_node->f_4 = 0;
  GT_STORE_P(node->f_0_ptr3 , (void *) next_node);
  if ((((((u8 *) GT_LOAD_P(void, frame.f_78)) - 0xc)) != gen_arru8_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_78)) - 4), 0xffffffff), status < 1)))
  {
    callee_0038142c((((u8 *) GT_LOAD_P(void, frame.f_78)) - 0xc), &frame.f_9f);
  }
  if (gen_data_004db7c0 != 0)
  {
    node = (void *) gen_arru32_004fb7d8;
    byte_position = 0;
    outcome = gen_data_004fb7d8;
    while (1)
    {
      callee_d63559_00381eb8(&frame.f_7c, outcome, &frame.f_8e);
      list_node = gen_callee_193cdb_fix62ca1b_0042f8d4(source, &frame.f_7c);
      node = ((void *) node) + 4;
      GT_LOAD_P(GenObj_up57_GenObjNest_002a62c0_1, list_node->f_0)->f_4 = byte_position;
      byte_position = byte_position + 1;
      next_node = (GenObj_up57_002a62c0_ptr2 *) (((u8 *) GT_LOAD_P(void, frame.f_7c)) - 0xc);
      if ((((void *) next_node) != gen_arru32_00570fd0) && ((status = gen_callee_a8109e_fixe0e4f2_0035c804((((u8 *) GT_LOAD_P(void, frame.f_7c)) - 4), 0xffffffff), status < 1)))
      {
        callee_0038142c(next_node, &frame.f_a0);
      }
      if (gen_data_004db7c0 <= byte_position)
        break;
      outcome = node->f_0_u32;
    }

  }
  return;
}
