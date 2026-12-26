/* GT PSP EBOOT 0x0041cb4c - VARIABLE_EVAL handler. */
#include "adhoc.h"

u32 adhoc_exec_variable_eval(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocSymbolVec *names;
    u32 index;
    GT_PTR32(GtAdhocObject) *slot;
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocObject *result_obj GT_SLOT_INIT;
    GtAdhocSymbol *sym GT_SLOT_INIT;
    GtAdhocSymbol *last_sym GT_SLOT_INIT;
    GtAdhocObject *arg GT_SLOT_INIT;
    GtAdhocObject *module GT_SLOT_INIT;
    GtAdhocObject *scope_obj;
    GtAdhocObject *accessor GT_SLOT_INIT;
    GtAdhocInst *inst;
    GtAdhocObject *tmp GT_SLOT_INIT;
    s32 count;
    u32 i;

    names = (GtAdhocSymbolVec *)(void *)&instr->operands[0];
    index = instr->operands[3].u;
    result_obj = 0;
    sym = 0;
    last_sym = 0;
    accessor = 0;
    tmp = 0;
    if ((u32)(GT_LOAD_P(GT_PTR32(GtAdhocSymbol), names->end) - GT_LOAD_P(GT_PTR32(GtAdhocSymbol), names->begin)) < 2) {
        slot = gt_vstack_var_slot(GT_LOAD_P(GtAdhocValueStack, f->stack), index);
        if (GT_LOAD_P(GtAdhocObject, *slot) == 0 || GT_LOAD_FN(GtFn_GtAdhocValueVtbl_is_defined_value, GT_LOAD_P(const GtAdhocValueVtbl, (GT_LOAD_P(GtAdhocObject, *slot))->vtbl)->is_defined_value)(GT_LOAD_P(GtAdhocObject, *slot)) == 0) {
            GtAdhocObject *spec GT_SLOT_INIT;
            GtAdhocObject *v1 GT_SLOT_INIT;
            GtAdhocObject *v2 GT_SLOT_INIT;

            spec = 0;
            v1 = 0;
            v2 = 0;
            gt_symvec_ref((GT_PTR32(GtAdhocSymbol) *) &sym, names, 0);
            gt_holder_init_empty(&v1);
            gt_holder_init_empty(&v2);
            gt_module_member_spec((GT_PTR32(GtAdhocObject) *) &spec, &sym, (GT_PTR32(GtAdhocObject) *) &v1, (GT_PTR32(GtAdhocObject) *) &v2);
            slot = gt_vstack_define_var(GT_LOAD_P(GtAdhocValueStack, f->stack), index, (GT_PTR32(GtAdhocObject) *) &spec);
            gt_holder_release(&spec);
            gt_holder_release(&v2);
            gt_holder_release(&v1);
            gt_symbol_release_slot(&sym);
        }
    } else {
        slot = gt_vstack_local_slot(GT_LOAD_P(GtAdhocValueStack, f->stack), index);
        if (GT_LOAD_P(GtAdhocObject, *slot) == 0 || GT_LOAD_FN(GtFn_GtAdhocValueVtbl_is_defined_value, GT_LOAD_P(const GtAdhocValueVtbl, (GT_LOAD_P(GtAdhocObject, *slot))->vtbl)->is_defined_value)(GT_LOAD_P(GtAdhocObject, *slot)) == 0) {
            GtAdhocObject *copy GT_SLOT_INIT;
            GtAdhocObject *lookup GT_SLOT_INIT;

            copy = 0;
            lookup = 0;
            result_obj = 0;
            gt_holder_init_nil_259438((GT_PTR32(GtAdhocObject) *) &result_obj);
            inst = GT_LOAD_P(GtAdhocInst, GT_LOAD_P(GtAdhocCode, f->code)->inst);
            if (inst == 0)
                gt_assert_fail(s_HInst_004ac2a4);
            slot = gt_vstack_var_slot(GT_LOAD_P(GtAdhocValueStack, f->stack), inst->field_0c);
            gt_holder_copy_272abc(&copy, slot);
            if (copy != 0) {
                gt_holder_init_nil_259438((GT_PTR32(GtAdhocObject) *) &lookup);
                gt_symvec_ref((GT_PTR32(GtAdhocSymbol) *) &sym, names, 0);
                GT_LOAD_FN(GtFn_GtAdhocValueVtbl_lookup_method, GT_LOAD_P(const GtAdhocValueVtbl, copy->vtbl)->lookup_method)(copy, &lookup, &sym);
                gt_symbol_release_slot(&sym);
                if (lookup != 0 && GT_LOAD_FN(GtFn_GtAdhocValueVtbl_lookup_method, GT_LOAD_P(const GtAdhocValueVtbl, lookup->vtbl)->lookup_method)(lookup, 0, 0) != 0) {
                    count = gt_symvec_count(names);
                    module = 0;
                    gt_holder_copy_thunk2(&module, &gt_holder_null_004f2ed8);
                    arg = 0;
                    gt_holder_init_empty(&arg);
                    if (1 < count) {
                        i = 1;
                        do {
                            if (lookup == 0)
                                gt_assert_fail(s_HValue_004ac28c);
                            tmp = 0;
                            gt_holder_init_empty(&tmp);
                            GT_LOAD_FN(GtFn_GtAdhocValueVtbl_value_1c, GT_LOAD_P(const GtAdhocValueVtbl, lookup->vtbl)->value_1c)(lookup, &arg, &tmp);
                            gt_holder_release(&tmp);
                            gt_holder_check_assign((GT_PTR32(GtAdhocObject) *) &module, (GT_PTR32(GtAdhocObject) *) &arg);
                            if (module == 0)
                                gt_assert_fail(s_HModule_004ac2ac);
                            gt_symvec_ref((GT_PTR32(GtAdhocSymbol) *) &sym, names, i);
                            GT_LOAD_FN(GtFn_GtAdhocValueVtbl_find_member, GT_LOAD_P(const GtAdhocValueVtbl, module->vtbl)->find_member)(module, &lookup, &sym);
                            gt_symbol_release_slot(&sym);
                            i++;
                        } while (lookup != 0 && (s32)i != count);
                    }
                    gt_holder_assign(&result_obj, lookup);
                    gt_holder_release(&arg);
                    gt_holder_release(&module);
                }
                gt_holder_release(&lookup);
            }
            if (result_obj == 0) {
                scope_obj = adhoc_frame_get_scope(f);
                {
                    GtAdhocObject *member = 0;
                    gt_hmodule_find_member((GT_PTR32(GtAdhocObject) *) &member, scope_obj, (GT_PTR32(GtAdhocObject) *) &result_obj, names);
                    gt_holder_release(&member);
                }
            }
            gt_symvec_last_ref((GT_PTR32(GtAdhocSymbol) *) &last_sym, names);
            gt_attribute_accessor_new((GT_PTR32(GtAdhocObject) *) &accessor, (GT_PTR32(GtAdhocSymbol) *) &last_sym, (GT_PTR32(GtAdhocObject) *) &copy, (GT_PTR32(GtAdhocObject) *) &result_obj);
            slot = gt_vstack_resolve_var(GT_LOAD_P(GtAdhocValueStack, f->stack), index, (GT_PTR32(GtAdhocObject) *) &accessor);
            gt_holder_release(&accessor);
            gt_symbol_release_slot(&last_sym);
            gt_holder_release(&copy);
            gt_holder_release(&result_obj);
        }
    }
    value = 0;
    gt_holder_init_empty(&value);
    if (GT_LOAD_P(GtAdhocObject, *slot) != 0)
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_copy, GT_LOAD_P(const GtAdhocValueVtbl, (GT_LOAD_P(GtAdhocObject, *slot))->vtbl)->assign_copy)(GT_LOAD_P(GtAdhocObject, *slot), &value);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
