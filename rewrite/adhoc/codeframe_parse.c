/* GT PSP EBOOT 0x0028d09c - parse a CodeFrame into HCode/HInst. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_codeframe_parse(GtAdhocCode *code, GtAdhocReader *reader)
{
    GtAdhocInst *inst;
    GtAdhocString *local_name GT_SLOT_INIT;
    GtAdhocParam def;
    GtAdhocObject *empty GT_SLOT_INIT;
    GtAdhocSymbol *sym GT_SLOT_INIT;
    GtAdhocInstr *instr;
    u32 saved_version;
    u32 count;
    u32 have;
    u32 i;
    u32 idx;
    u32 line;
    u8 byte;
    u8 ibuf[5];
    u8 alloc_tmp[16];

    saved_version = reader->version;
    local_name = gt_adhoc_empty_string;
    inst = GT_LOAD_P(GtAdhocInst, code->inst);

    if ((s32)saved_version < 8) {
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        inst->version = saved_version;
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        adhoc_read_symbol(reader, &inst->source);
        adhoc_read_u32(reader, &count);
        empty = 0;
        gt_holder_init_empty(&empty);
        gt_symbol_retain_copy(&def.name, &gt_holder_null_symbol_004f2fdc);
        def.local_index = -1;
        gt_holder_copy_272abc(&def.value, &empty);
        have = (u32)((u8 *)GT_LOAD_P(GtAdhocParam, code->params_end) - (u8 *)GT_LOAD_P(GtAdhocParam, code->params_begin)) /
               (u32)sizeof(GtAdhocParam);
        if (count < have) {
            gt_vector_erase(&code->params_begin, GT_LOAD_P(GtAdhocParam, code->params_begin) + count,
                            GT_LOAD_P(GtAdhocParam, code->params_end));
        } else {
            gt_vector_fill_insert_param(&code->params_begin, GT_LOAD_P(GtAdhocParam, code->params_end),
                                        count - have, &def);
        }
        gt_holder_release(&def.value);
        gt_symbol_release_slot(&def.name);
        gt_holder_release(&empty);
        for (i = 0; i < count; i++) {
            adhoc_read_symbol(reader, &local_name);
            sym = 0;
            gt_symbol_from_string((GT_PTR32(GtAdhocSymbol) *) &sym, &local_name);
            gt_symbol_assign(&GT_LOAD_P(GtAdhocParam, code->params_begin)[i].name, &sym);
            gt_symbol_release_slot(&sym);
            GT_LOAD_P(GtAdhocParam, code->params_begin)[i].local_index = (s32)i;
        }
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        inst->field_0c = count;
    } else {
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        byte = adhoc_read_u8_raw(reader);
        inst->has_debug = (u8)(byte == 1);
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        inst->version = (u32)adhoc_read_u8_raw(reader);
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        reader->version = inst->version;
        if ((s32)inst->version < 9) {
            /* The original passes an uninitialised frame local (sp+76) as the empty path. */
            char empty_local[4];

            empty_local[0] = '\0';
            gt_string_assign_cstr(&inst->source, empty_local, gt_strlen(empty_local));
        } else if (inst->has_debug != 0) {
            if (inst == 0)
                gt_assert_fail(s_HInst_004ade08);
            adhoc_read_symbol(reader, &inst->source);
            inst = GT_LOAD_P(GtAdhocInst, code->inst);
        }
        if ((s32)inst->version > 11) {
            byte = adhoc_read_u8_raw(reader);
            inst->has_rest = (u8)(byte == 1);
        }
        /* Parameter table. */
        adhoc_read_u32(reader, &count);
        empty = 0;
        gt_holder_init_empty(&empty);
        gt_symbol_retain_copy(&def.name, &gt_holder_null_symbol_004f2fdc);
        def.local_index = -1;
        gt_holder_copy_272abc(&def.value, &empty);
        have = (u32)((u8 *)GT_LOAD_P(GtAdhocParam, code->params_end) - (u8 *)GT_LOAD_P(GtAdhocParam, code->params_begin)) /
               (u32)sizeof(GtAdhocParam);
        if (count < have) {
            gt_vector_erase(&code->params_begin, GT_LOAD_P(GtAdhocParam, code->params_begin) + count,
                            GT_LOAD_P(GtAdhocParam, code->params_end));
        } else {
            gt_vector_fill_insert_param(&code->params_begin, GT_LOAD_P(GtAdhocParam, code->params_end),
                                        count - have, &def);
        }
        gt_holder_release(&def.value);
        gt_symbol_release_slot(&def.name);
        gt_holder_release(&empty);
        for (i = 0; i < count; i++) {
            adhoc_read_symbol(reader, &local_name);
            sym = 0;
            gt_symbol_from_string((GT_PTR32(GtAdhocSymbol) *) &sym, &local_name);
            gt_symbol_assign(&GT_LOAD_P(GtAdhocParam, code->params_begin)[i].name, &sym);
            gt_symbol_release_slot(&sym);
            adhoc_read_u32(reader, &idx);
            GT_LOAD_P(GtAdhocParam, code->params_begin)[i].local_index = (s32)idx;
        }
        /* Captured table. */
        adhoc_read_u32(reader, &count);
        empty = 0;
        gt_holder_init_empty(&empty);
        gt_symbol_retain_copy(&def.name, &gt_holder_null_symbol_004f2fdc);
        def.local_index = -1;
        gt_holder_copy_272abc(&def.value, &empty);
        have = (u32)((u8 *)GT_LOAD_P(GtAdhocParam, code->captured_end) - (u8 *)GT_LOAD_P(GtAdhocParam, code->captured_begin)) /
               (u32)sizeof(GtAdhocParam);
        if (count < have) {
            gt_vector_erase(&code->captured_begin, GT_LOAD_P(GtAdhocParam, code->captured_begin) + count,
                            GT_LOAD_P(GtAdhocParam, code->captured_end));
        } else {
            gt_vector_fill_insert_param(&code->captured_begin, GT_LOAD_P(GtAdhocParam, code->captured_end),
                                        count - have, &def);
        }
        gt_holder_release(&def.value);
        gt_symbol_release_slot(&def.name);
        gt_holder_release(&empty);
        for (i = 0; i < count; i++) {
            adhoc_read_symbol(reader, &local_name);
            sym = 0;
            gt_symbol_from_string((GT_PTR32(GtAdhocSymbol) *) &sym, &local_name);
            gt_symbol_assign(&GT_LOAD_P(GtAdhocParam, code->captured_begin)[i].name, &sym);
            gt_symbol_release_slot(&sym);
            adhoc_read_u32(reader, &idx);
            GT_LOAD_P(GtAdhocParam, code->captured_begin)[i].local_index = (s32)idx;
        }
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        adhoc_read_u32(reader, &inst->field_0c);
    }

    inst = GT_LOAD_P(GtAdhocInst, code->inst);
    if ((s32)reader->version < 11) {
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        adhoc_read_u32(reader, &inst->local_count);
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        adhoc_read_u32(reader, &inst->stack_size);
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        inst->static_count = inst->local_count;
    } else {
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        adhoc_read_u32(reader, &inst->stack_size);
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        adhoc_read_u32(reader, &inst->local_count);
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        adhoc_read_u32(reader, &inst->static_count);
    }

    adhoc_read_u32(reader, &count);
    adhoc_hcode_clear(code);
    inst = GT_LOAD_P(GtAdhocInst, code->inst);
    if (inst == 0)
        gt_assert_fail(s_HInst_004ade08);
    gt_vector_reserve_instr(&inst->instr_begin, count);
    for (i = 0; i < count; i++) {
        inst = GT_LOAD_P(GtAdhocInst, code->inst);
        if (inst == 0)
            gt_assert_fail(s_HInst_004ade08);
        line = 0;
        byte = 0;
        if (inst->has_debug == 0) {
            byte = adhoc_read_u8_raw(reader);
        } else {
            adhoc_stream_read(reader, ibuf, 5);
            line = (u32)ibuf[0] | ((u32)ibuf[1] << 8) |
                   ((u32)ibuf[2] << 16) | ((u32)ibuf[3] << 24);
            byte = ibuf[4];
        }
        instr = adhoc_instr_new((u32)byte);
        GT_LOAD_FN(GtFn_GtAdhocInstrVtbl_set_line, GT_LOAD_P(const GtAdhocInstrVtbl, instr->vtbl)->set_line)(instr, line);
        GT_LOAD_FN(GtFn_GtAdhocInstrVtbl_read, GT_LOAD_P(const GtAdhocInstrVtbl, instr->vtbl)->read)(instr, reader);
        adhoc_inst_push(code, instr);
    }

    reader->version = saved_version;
    if (local_name != 0 &&
        GT_STRING_REP(local_name) != gt_adhoc_empty_rep_00570fd0 &&
        gt_atomic_add((char *)local_name - 4, -1) < 1) {
        gt_string_rep_destroy(GT_STRING_REP(local_name), alloc_tmp);
    }
}
