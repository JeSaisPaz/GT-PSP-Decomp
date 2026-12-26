/* GT PSP EBOOT 0x0025e518 - read CLASS_DEFINE symbol and base/interface list. */
#include "adhoc.h"

void adhoc_read_class_define(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    GtAdhocString *name GT_SLOT_INIT;
    GtAdhocSymbol *sym GT_SLOT_INIT;
    u8 alloc_tmp[16];

    name = gt_adhoc_empty_string;
    sym = 0;
    adhoc_read_symbol(reader, &name);
    gt_symbol_from_string((GT_PTR32(GtAdhocSymbol) *) &sym, &name);
    gt_symbol_assign(&instr->operands[0].sym, &sym);
    gt_symbol_release_slot(&sym);
    gt_instr_read_symvec(instr, 1, reader);
    if (name != 0 &&
        GT_STRING_REP(name) != gt_adhoc_empty_rep_00570fd0 &&
        gt_atomic_add((char *)name - 4, -1) < 1) {
        gt_string_rep_destroy(GT_STRING_REP(name), alloc_tmp);
    }
}
