/* GT PSP EBOOT 0x00271f54 - read a u32-counted list of symbols into a vector. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_symbol_list(GtAdhocSymbolVec *out_vec, GtAdhocReader *reader)
{
    GtAdhocString *name GT_SLOT_INIT;
    GtAdhocSymbol *default_sym GT_SLOT_INIT;
    GtAdhocSymbol *tmp_sym GT_SLOT_INIT;
    GtAdhocString *local_name GT_SLOT_INIT;
    u32 count;
    u32 have;
    u32 i;
    u8 alloc_tmp[16];

    local_name = gt_adhoc_empty_string;
    adhoc_read_u32(reader, &count);
    gt_symbol_default((GT_PTR32(GtAdhocSymbol) *) &default_sym);
    have = (u32)(GT_LOAD_P(GT_PTR32(GtAdhocSymbol), out_vec->end) - GT_LOAD_P(GT_PTR32(GtAdhocSymbol), out_vec->begin));
    if (count < have) {
        gt_vector_erase_sym(out_vec, GT_LOAD_P(GT_PTR32(GtAdhocSymbol), out_vec->begin) + count, GT_LOAD_P(GT_PTR32(GtAdhocSymbol), out_vec->end));
    } else {
        gt_vector_fill_insert_sym(out_vec, GT_LOAD_P(GT_PTR32(GtAdhocSymbol), out_vec->end), count - have, &default_sym);
    }
    gt_symbol_release_slot(&default_sym);
    for (i = 0; i < count; i++) {
        name = local_name;
        adhoc_read_symbol(reader, &name);
        local_name = name;
        gt_symbol_from_string((GT_PTR32(GtAdhocSymbol) *) &tmp_sym, &local_name);
        gt_symbol_assign(&GT_LOAD_P(GT_PTR32(GtAdhocSymbol), out_vec->begin)[i], &tmp_sym);
        gt_symbol_release_slot(&tmp_sym);
    }
    if (local_name != 0 &&
        GT_STRING_REP(local_name) != gt_adhoc_empty_rep_00570fd0 &&
        gt_atomic_add((char *)local_name - 4, -1) < 1) {
        gt_string_rep_destroy(GT_STRING_REP(local_name), alloc_tmp);
    }
}
