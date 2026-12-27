/* GT PSP EBOOT 0x0025edc8 - enter a call: bind parameters and push a call frame. */
#include "adhoc.h"
#if !GT_GUEST_LAYOUT
#include "script_guard.inc"
#endif

static void vm_bind_param(GtAdhocValueStack *stack, GtAdhocParam *param,
                          void *source)
{
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocObject *nil GT_SLOT_INIT;

    value = 0;
    nil = 0;
    gt_value_nil(&nil);
    gt_module_member_spec((GT_PTR32(GtAdhocObject) *) &value, param, source, (GT_PTR32(GtAdhocObject) *) &nil);
    (void)gt_vstack_define_var(stack, (u32)param->local_index, (GT_PTR32(GtAdhocObject) *) &value);
    gt_holder_release(&value);
    gt_holder_release(&nil);
}

s32 adhoc_call_code(GtAdhocThread *f, GT_PTR32(GtAdhocCode) *code_slot, GT_PTR32(GtAdhocObject) *result,
                    s32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocCallFrame *call;
    GtAdhocCode *code;
    GtAdhocInst *inst;
    GtAdhocObject *scope;
    GtAdhocObject *nil GT_SLOT_INIT;
    GtAdhocParam *params;
    GtAdhocParam *captured;
    u32 param_count;
    u32 captured_count;
    u32 index;
    s32 last;

#if !GT_GUEST_LAYOUT
    if (script_skips(f, GT_LOAD_P(GtAdhocCode, *code_slot)))
        return 0;
#endif
    call = (GtAdhocCallFrame *)gt_alloc(0x24, 4);
    GT_STORE_P(call->vtbl , &gt_frame_vtbl_004cf6c0);
    GT_STORE_P(call->scope , GT_LOAD_P(GtAdhocObject, f->scope));
    GT_STORE_P(call->code , GT_LOAD_P(GtAdhocCode, f->code));
    GT_STORE_P(call->pc , GT_LOAD_P(GT_PTR32(GtAdhocInstr), f->pc));
    GT_STORE_P(call->stack , GT_LOAD_P(GtAdhocValueStack, f->stack));
    call->base_pc = f->base_pc;
    GT_STORE_P(call->field_18 , gt_adhoc_empty_string);
    GT_STORE_P(call->field_1c , gt_adhoc_empty_string);
    call->line = f->line;
    code = GT_LOAD_P(GtAdhocCode, *code_slot);
    if (code == 0)
        gt_assert_fail(s_HCode_004ac2f0);
    scope = GT_LOAD_P(GtAdhocObject, code->scope);
    if (scope == 0 || scope->strong_refs == 0)
        GT_STORE_P(f->scope , 0);
    else
        GT_STORE_P(f->scope , scope);
    GT_STORE_P(f->code , code);
    gt_obj_retain(code);
    adhoc_jump(f, 0);
    inst = GT_LOAD_P(GtAdhocInst, code->inst);
    if (inst == 0)
        gt_assert_fail(s_HInst_004ac2a4);
    captured = GT_LOAD_P(GtAdhocParam, code->captured_begin);
    captured_count = (u32)(GT_LOAD_P(GtAdhocParam, code->captured_end) - captured);
    GT_STORE_P(f->stack , gt_vstack_new_26e818(inst->static_count, captured_count,
                                    inst->local_count, inst->stack_size));
    f->call_depth = f->call_depth + 1;
    f->base_pc = (u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin)) + 1;
    nil = 0;
    gt_value_nil(&nil);
    gt_holder_assign(&f->result, nil);
    gt_holder_release(&nil);
    (void)gt_vstack_define_var(GT_LOAD_P(GtAdhocValueStack, f->stack), inst->field_0c, result);
    params = GT_LOAD_P(GtAdhocParam, code->params_begin);
    if (params != GT_LOAD_P(GtAdhocParam, code->params_end)) {
        param_count = (u32)(GT_LOAD_P(GtAdhocParam, code->params_end) - params);
        last = (s32)param_count - 1;
        if (argc < (s32)param_count) {
            s32 i;

            for (i = 0; i < argc; ++i)
                vm_bind_param(GT_LOAD_P(GtAdhocValueStack, f->stack), &params[i], &argv[i]);
            for (i = argc; i < last; ++i)
                vm_bind_param(GT_LOAD_P(GtAdhocValueStack, f->stack), &params[i], &params[i].value);
            if (inst->has_rest == 0) {
                vm_bind_param(GT_LOAD_P(GtAdhocValueStack, f->stack), &params[last], &params[last].value);
            } else {
                GtAdhocObject *array GT_SLOT_INIT;

                array = 0;
                gt_array_holder_new_empty((GT_PTR32(GtAdhocObject) *) &array);
                vm_bind_param(GT_LOAD_P(GtAdhocValueStack, f->stack), &params[last], &array);
                gt_holder_release(&array);
            }
        } else {
            s32 i;

            for (i = 0; i < last; ++i)
                vm_bind_param(GT_LOAD_P(GtAdhocValueStack, f->stack), &params[i], &argv[i]);
            if (inst->has_rest == 0) {
                vm_bind_param(GT_LOAD_P(GtAdhocValueStack, f->stack), &params[last], &argv[last]);
            } else {
                GtAdhocArray *array;
                GtAdhocObject *array_obj GT_SLOT_INIT;
                u32 extra;
                u32 k;

                array_obj = 0;
                extra = (u32)(argc - last);
                gt_array_holder_new((GT_PTR32(GtAdhocObject) *) &array_obj, extra);
                array = (GtAdhocArray *)(void *)array_obj;
                for (k = 0; ((s32) k) < ((s32) extra); ++k) {
                    if (&argv[last + (s32)k] != &GT_LOAD_P(GT_PTR32(GtAdhocObject), array->begin)[k])
                        gt_holder_assign(&GT_LOAD_P(GT_PTR32(GtAdhocObject), array->begin)[k], GT_LOAD_P(GtAdhocObject, argv[last + (s32)k]));
                }
                vm_bind_param(GT_LOAD_P(GtAdhocValueStack, f->stack), &params[last], &array_obj);
                gt_holder_release(&array_obj);
            }
        }
    }
    if (captured != GT_LOAD_P(GtAdhocParam, code->captured_end)) {
        captured_count = (u32)(GT_LOAD_P(GtAdhocParam, code->captured_end) - GT_LOAD_P(GtAdhocParam, code->captured_begin));
        for (index = 0; ((s32) index) < ((s32) captured_count); ++index) {
            GtAdhocParam *capture;

            capture = &GT_LOAD_P(GtAdhocParam, code->captured_begin)[index];
            vm_bind_param(GT_LOAD_P(GtAdhocValueStack, f->stack), capture, &capture->value);
        }
    }
    GT_STORE_P(f->field_14 , GT_LOAD_P(GtAdhocString, inst->source));
    index = (u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin));
    if (GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) == GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_cap)) {
        GtAdhocControlEntry *ptr GT_SLOT_INIT;

        ptr = (GtAdhocControlEntry *)(void *)call;
        gt_vector_insert_ctrl(&f->control_begin, GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end), &ptr);
    } else {
        GT_STORE_P(*GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end), (GtAdhocControlEntry *)(void *)call);
        GT_STORE_P(f->control_end , GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) + 1);
    }
    adhoc_frame_set_state(f, 3);
#if !GT_GUEST_LAYOUT
    script_call(f, inst, index);
#endif
    return (s32)index;
}
