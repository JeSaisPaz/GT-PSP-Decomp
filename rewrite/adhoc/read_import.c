/* GT PSP EBOOT 0x0025e5e8 - read IMPORT symbol list, module symbol and v10 alias. */
#include "adhoc.h"

void adhoc_read_import(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    GtAdhocString *name GT_SLOT_INIT;
    GtAdhocSymbol *sym GT_SLOT_INIT;
    u8 alloc_tmp[16];

    gt_instr_read_symvec(instr, 0, reader);
    name = gt_adhoc_empty_string;
    adhoc_read_symbol(reader, &name);
    sym = 0;
    gt_symbol_from_string((GT_PTR32(GtAdhocSymbol) *) &sym, &name);
    gt_symbol_assign(&instr->operands[3].sym, &sym);
    gt_symbol_release_slot(&sym);
    if ((s32)reader->version > 9) {
        adhoc_read_symbol(reader, &name);
        sym = 0;
        gt_symbol_from_string((GT_PTR32(GtAdhocSymbol) *) &sym, &name);
        gt_symbol_assign(&instr->operands[4].sym, &sym);
        gt_symbol_release_slot(&sym);
    }
    if (name != 0 &&
        GT_STRING_REP(name) != gt_adhoc_empty_rep_00570fd0 &&
        gt_atomic_add((char *)name - 4, -1) < 1) {
        gt_string_rep_destroy(GT_STRING_REP(name), alloc_tmp);
    }
}
