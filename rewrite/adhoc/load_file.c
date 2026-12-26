/* GT PSP EBOOT 0x002987b8 - load an .adc container from a file into HCode. */
#include "adhoc.h"

void *adhoc_load_file(void *out_code_slot, void *unused, void *path_slot)
{
    /* Mirrors the original frame layout; the stream keeps a pointer to buffer. */
    struct LoadFrame {
        u32 vector_tmp[1];
        GT_PTR32(GtAdhocCode) code_slot;
        GT_PTR32(GtAdhocCode) tmp_holder;
        GT_PTR32(GtAdhocStream) stream;
        u8 header[8];
        GtAdhocReader reader;
        u8 buffer[0x100C];
        u32 pad[2]; /* matches the original 0x1070-byte frame */
    } frame;
    GtAdhocCode *code;
    u32 version;
    u32 size;

    (void)unused;
    gt_holder_copy_28c470(out_code_slot, &gt_holder_null_004f2ed8);
    gt_filestream_new(&frame.stream, frame.buffer);
    if (GT_LOAD_P(GtAdhocStream, frame.stream) == 0)
        gt_assert_fail(s_HFileStream_004ae65c);
    if (gt_filestream_open(GT_LOAD_P(GtAdhocStream, frame.stream), path_slot, 1) != 0) {
        adhoc_reader_ctor(&frame.reader, &frame.stream);
        adhoc_stream_read(&frame.reader, frame.header, 8);
        if (gt_memcmp(frame.header, s_ADCH_004ae668, 4) == 0) {
            version = gt_parse_uint((const char *)(frame.header + 4), 0, 10);
            if ((s32)version > 8)
                adhoc_read_symbol_table(&frame.reader);
            code = (GtAdhocCode *)gt_alloc(0x34, 4);
            adhoc_hcode_ctor(code, version);
            GT_STORE_P(frame.code_slot , code);
            gt_holder_copy_thunk2(&frame.tmp_holder, &frame.code_slot);
            if (out_code_slot != &frame.tmp_holder)
                gt_holder_assign(out_code_slot, GT_LOAD_P(GtAdhocCode, frame.tmp_holder));
            gt_holder_release(&frame.tmp_holder);
            code = GT_LOAD_P(GtAdhocCode, *(GT_PTR32(GtAdhocCode) *)out_code_slot);
            if (code == 0)
                gt_assert_fail(s_HCode_004ae588);
            adhoc_codeframe_parse(code, &frame.reader);
        }
        else {
            frame.header[4] = 0;
        }
        GT_LOAD_FN(GtFn_GtAdhocStreamVtbl_destroy, GT_LOAD_P(const GtAdhocStreamVtbl, GT_LOAD_P(GtAdhocStream, frame.stream)->vtbl)->destroy)(GT_LOAD_P(GtAdhocStream, frame.stream));
        gt_vector_destroy_str(GT_LOAD_P(GT_PTR32(GtAdhocString), frame.reader.symbols_begin), GT_LOAD_P(GT_PTR32(GtAdhocString), frame.reader.symbols_end));
        if (GT_LOAD_P(GT_PTR32(GtAdhocString), frame.reader.symbols_begin) != 0) {
            size = (u32)((u8 *)GT_LOAD_P(GT_PTR32(GtAdhocString), frame.reader.symbols_cap) - (u8 *)GT_LOAD_P(GT_PTR32(GtAdhocString), frame.reader.symbols_begin));
            gt_free_257c54(GT_LOAD_P(GT_PTR32(GtAdhocString), frame.reader.symbols_begin), (size >> 2) << 2, 4);
        }
        gt_tree_fini(&frame.reader.field_04, GT_LOAD_P(void, frame.reader.tree_root));
        gt_holder_release(&frame.reader.stream);
    }
    gt_holder_release(&frame.stream);
    return out_code_slot;
}
