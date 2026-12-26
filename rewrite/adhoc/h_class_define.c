/* GT PSP EBOOT 0x0041f158 - CLASS_DEFINE handler. */
#include "adhoc.h"

u32 adhoc_exec_class_define(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *scope;
    GtAdhocObject *body GT_SLOT_INIT;
    GtAdhocObject *existing GT_SLOT_INIT;
    GtAdhocObject *result GT_SLOT_INIT;
    GtAdhocObject *base GT_SLOT_INIT;
    GtAdhocObject *argname GT_SLOT_INIT;
    GtAdhocObject *argbase GT_SLOT_INIT;
    GtAdhocObject *symval GT_SLOT_INIT;
    GtAdhocObject *nil GT_SLOT_INIT;
    GT_PTR32(struct GtAdhocObject) args[2];
    GtAdhocString *str GT_SLOT_INIT;
    u8 alloc_tmp[16];
    void *meta;

    body = 0;
    gt_holder_init_empty(&body);
    existing = 0;
    gt_holder_init_nil_259438((GT_PTR32(GtAdhocObject) *) &existing);
    result = 0;
    gt_holder_copy_2780d8(&result, &gt_holder_null_004f2ed8);
    scope = adhoc_frame_get_scope(f);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_find_member, GT_LOAD_P(const GtAdhocValueVtbl, scope->vtbl)->find_member)(scope, &existing, (void *)&instr->operands[0]);
    if (!gt_holder_is_class((GT_PTR32(GtAdhocObject) *) &existing)) {
        base = 0;
        gt_holder_copy_2780d8(&base, &gt_holder_null_004f2ed8);
        gt_hmodule_resolve_import(scope, (GT_PTR32(GtAdhocObject) *) &body,
                                  (GtAdhocSymbolVec *)(void *)&instr->operands[1]);
        if (gt_value_convert_class((GT_PTR32(GtAdhocObject) *) &base, (GT_PTR32(GtAdhocObject) *) &body)) {
            argname = 0;
            argbase = 0;
            gt_holder_init_empty(&argname);
            gt_holder_init_empty(&argbase);
            str = 0;
            gt_string_from_cstr(&str, (const char *)GT_LOAD_P(GtAdhocString, GT_LOAD_P(GtAdhocSymbol, instr->operands[0].sym)->text),
                                alloc_tmp);
            symval = 0;
            gt_value_symbol_from_string(&symval, &str);
            if ((GT_PTR32(GtAdhocObject) *) &argname != (GT_PTR32(GtAdhocObject) *) &symval)
                gt_holder_assign(&argname, symval);
            gt_holder_release(&symval);
            if (str != 0 &&
                GT_STRING_REP(str) != gt_adhoc_empty_rep_00570fd0 &&
                gt_atomic_add((char *)str - 4, -1) < 1) {
                gt_string_rep_destroy(GT_STRING_REP(str), alloc_tmp);
            }
            if ((GT_PTR32(GtAdhocObject) *) &argbase != (GT_PTR32(GtAdhocObject) *) &base)
                gt_holder_assign(&argbase, base);
            meta = gt_global_class_meta();
            GT_STORE_P(args[0], argname);
            GT_STORE_P(args[1], argbase);
            gt_class_define_object(meta, (GT_PTR32(GtAdhocObject) *) &result, &gt_global_symbol_004f2fe0,
                                   2, args);
            gt_module_define_class(scope, (GT_PTR32(GtAdhocObject) *) &result);
            gt_holder_release(&argbase);
            gt_holder_release(&argname);
        }
        gt_holder_release(&base);
    } else {
        if (existing == 0)
            gt_assert_fail(s_HValue_004ac28c);
        nil = 0;
        gt_holder_init_empty(&nil);
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_value_1c, GT_LOAD_P(const GtAdhocValueVtbl, existing->vtbl)->value_1c)(existing, &body, &nil);
        gt_holder_release(&nil);
        (void)gt_value_convert_class((GT_PTR32(GtAdhocObject) *) &result, (GT_PTR32(GtAdhocObject) *) &body);
    }
    gt_frame_push_scope(f, result);
    gt_holder_release(&result);
    gt_holder_release(&existing);
    return gt_holder_release(&body);
}
