/* GT PSP EBOOT 0x002bb7ec - leaf helper */
#include "r5_up98.h"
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

void r5_up98_002bb7ec(GenObj_up98_arg0_7d86db *value, GenObj_up98_002bb7ec_table *table)
{
  GenObj_up98_002bb7ec_link *link;
  s32 index;
  index = value->f_c;
  link = &table->links[index];
  if (GT_LOAD_P(GenObj_up98_002bb7ec_table, link->next.table) == 0)
  {
    value->f_4 = link->prev.raw;
  }
  else
  {
    GT_LOAD_P(GenObj_up98_002bb7ec_table, link->next.table)->links[index].prev.raw = link->prev.raw;
    index = value->f_c;
  }
  link = &table->links[index];
  if (GT_LOAD_P(GenObj_up98_002bb7ec_table, link->prev.table) == 0)
  {
    value->f_8 = link->next.raw;
  }
  else
  {
    GT_LOAD_P(GenObj_up98_002bb7ec_table, link->prev.table)->links[index].next.raw = link->next.raw;
    index = value->f_c;
  }
  table->links[index].next.raw = 0;
  table->links[value->f_c].prev.raw = 0;
  return;
}
