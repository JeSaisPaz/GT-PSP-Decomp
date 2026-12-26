/* GT PSP EBOOT 0x0025e2cc - read ATTRIBUTE_PUSH symbol list (pre-v6 single symbol). */
#include "adhoc.h"

void adhoc_read_attribute_push(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    if ((s32)reader->version < 6) {
        GtAdhocString *name GT_SLOT_INIT;
        GtAdhocSymbol *sym GT_SLOT_INIT;
        GtAdhocSymbolVec vec;
        u8 alloc_tmp[16];

        name = gt_adhoc_empty_string;
        sym = 0;
        adhoc_read_symbol(reader, &name);
        gt_symbol_from_string((GT_PTR32(GtAdhocSymbol) *) &sym, &name);
        GT_STORE_P(vec.begin , 0);
        GT_STORE_P(vec.end , 0);
        GT_STORE_P(vec.cap , 0);
        gt_symbol_vec_ctor_one(&vec, &sym);
        gt_symbol_vec_assign((GtAdhocSymbolVec *)(void *)&instr->operands[0], &vec);
        gt_symbol_vec_destroy(&vec);
        gt_symbol_release_slot(&sym);
        if (name != 0 &&
            GT_STRING_REP(name) != gt_adhoc_empty_rep_00570fd0 &&
            gt_atomic_add((char *)name - 4, -1) < 1) {
            gt_string_rep_destroy(GT_STRING_REP(name), alloc_tmp);
        }
    } else {
        gt_instr_read_symvec(instr, 0, reader);
    }
}
