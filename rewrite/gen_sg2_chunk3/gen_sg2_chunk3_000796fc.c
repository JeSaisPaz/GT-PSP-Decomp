/* GT PSP EBOOT 0x000796fc - leaf helper */
#include "gen_sg2_chunk3.h"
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

void gen_sg2_chunk3_000796fc(GenObj_sg2_chunk3_arg0_b9660a *value)
{
  GenObj_sg2_chunk3_000796fc_obj1 *list;
  GenObj_sg2_chunk3_000796fc_tmp *entry;
  void *item;
  void *name;
  void *data;
  s32 offset;
  s32 kind;

  for (offset = 0; offset < (s32) (__INTPTR_TYPE__) gen_callee_bef516_000672e0(value->f_60); offset++)
  {
    item = gen_callee_311447_00067c5c(value->f_60, offset);
    gen_callee_845619_000669e0(item, GT_LOAD_P(s32, value->f_50));
  }

  for (offset = 0;; offset++)
  {
    list = (GenObj_sg2_chunk3_000796fc_obj1 *) GT_LOAD_P(s32, value->f_50);
    if ((s32) (__INTPTR_TYPE__) GT_LOAD_FN(GenVfn_000796fc_1, GT_LOAD_P(GenVt_000796fc_obj1, list->f_0)->f_c)(list) <= offset)
      return;
    list = (GenObj_sg2_chunk3_000796fc_obj1 *) GT_LOAD_P(s32, value->f_50);
    if (GT_LOAD_FN(GenVfn_000796fc_2, GT_LOAD_P(GenVt_000796fc_obj1, list->f_0)->f_18)(list, offset) == 0)
      continue;
    list = (GenObj_sg2_chunk3_000796fc_obj1 *) GT_LOAD_P(s32, value->f_50);
    name = GT_LOAD_FN(GenVfn_000796fc_2, GT_LOAD_P(GenVt_000796fc_obj1, list->f_0)->f_10)(list, offset);
    list = (GenObj_sg2_chunk3_000796fc_obj1 *) GT_LOAD_P(s32, value->f_50);
    data = GT_LOAD_FN(GenVfn_000796fc_2, GT_LOAD_P(GenVt_000796fc_obj1, list->f_0)->f_14)(list, offset);

    /* kind of the item: the last of the seven type names that equals its name */
    for (kind = 6; kind >= 0; kind--)
      if (gen_callee_02250e_003778c4(GT_LOAD_P(u8, gen_tbl_0048584c[kind]), name) == 0)
        break;

    if (kind == 1 || kind == 3)
    {
      u32 owner = value->f_60;
      item = gen_callee_0c0786_0035e344(0x7c);
      if (kind == 1)
        gen_callee_f2694d_0007bfbc(item, data, owner);
      else
        gen_callee_466f68_0007b4fc(item, data, owner);
      entry = gen_callee_252429_003a015c(gen_callee_c35605_000669a0(item, 3));
      if (entry != 0)
      {
        gen_callee_9f98f4_00080720(entry);
        entry->f_c = 0x90;
      }
      gen_callee_410f69_00066dec(item, 1);
    }
    else if (kind == 5 || kind == 6)
    {
      u32 owner = value->f_60;
      item = gen_callee_0c0786_0035e344(0x78);
      if (kind == 5)
        gen_callee_993a7a_0007a750(item, data, owner);
      else
        gen_callee_dc0374_0007a4f0(item, data, owner);
      gen_callee_410f69_00066dec(item, 1);
    }
  }
}
