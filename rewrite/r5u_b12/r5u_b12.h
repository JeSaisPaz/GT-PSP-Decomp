/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 5u batch 12 helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R5U_B12_H
#define GT_R5U_B12_H
#include "../include/gt_types.h"
#include "../r5u_core/r5u_core.h"

typedef struct R5uB12PsmfIo_002c9ef0 {
    GT_PTR32(u8) buf;
    s32 size;
} R5uB12PsmfIo_002c9ef0;

extern void r5u_b12_callee_00308e58(void *ctx);
extern void r5u_b12_callee_002c9d14(R5uObj_002c9d14_value *value);
extern s32 r5u_b12_callee_003089ac(void *reader, void *source, void *param3);
extern s32 r5u_b12_callee_00308650(void *reader, R5uB12PsmfIo_002c9ef0 *io);
extern void *r5u_b12_callee_003275e0(u32 size);
extern void *r5u_b12_callee_00331840(u32 align, u32 size);
extern void *r5u_b12_callee_00331da0(u32 size);
extern void *r5u_b12_callee_003274d8(u32 align, u32 size);
extern s32 r5u_b12_callee_002c8db4(void *data, s32 packets, void *param);

extern s32 r5u_b12_imp_scePsmfVerifyPsmf_00476f88(void *psmf);
extern s32 r5u_b12_imp_sceMpegRingbufferQueryMemSize_00476dc8(s32 packets);
extern s32 r5u_b12_imp_sceMpegRingbufferConstruct_00476d40(u8 *ringbuffer, s32 packets, void *data, s32 size, s32 (*callback)(void *, s32, void *), void *cb_param);
extern s32 r5u_b12_imp_sceMpegQueryMemSize_00476db8(s32 delay);
extern s32 r5u_b12_imp_sceMpegCreate_00476dd0(void *mpeg, void *data, s32 size, u8 *ringbuffer, s32 frame_width, s32 unk1, s32 unk2);
extern s32 r5u_b12_imp_sceMpegAvcDecodeMode_00476d90(void *mpeg, s32 *mode);
extern s32 r5u_b12_imp_sceMpegQueryStreamOffset_00476d38(void *mpeg, void *psmf, u32 *offset);
extern s32 r5u_b12_imp_sceMpegQueryStreamSize_00476d68(void *psmf, s32 *size);
extern s32 r5u_b12_imp_scePsmfQueryStreamOffset_00476f98(void *psmf, u32 *offset);
extern s32 r5u_b12_imp_scePsmfQueryStreamSize_00476fb8(void *psmf, u32 *size);
extern s32 r5u_b12_imp_scePsmfSetPsmf_00476fd0(u8 *handle, void *psmf);
extern s32 r5u_b12_imp_scePsmfGetPsmfVersion_00476fe0(u8 *handle);
extern s32 r5u_b12_imp_scePsmfGetPresentationStartTime_00476fa8(u8 *handle, u32 *time);
extern s32 r5u_b12_imp_scePsmfGetPresentationEndTime_00476fc8(u8 *handle, u32 *time);
extern s32 r5u_b12_imp_scePsmfGetNumberOfSpecificStreams_00476fa0(u8 *handle, s32 stream_id);
extern s32 r5u_b12_imp_scePsmfSpecifyStream_00476f90(u8 *handle, s32 stream_id);
extern s32 r5u_b12_imp_scePsmfGetCurrentStreamType_00476fd8(u8 *handle, s32 *type, s32 *info);
extern s32 r5u_b12_imp_scePsmfCheckEPmap_00476fc0(u8 *handle);
extern s32 r5u_b12_imp_scePsmfGetVideoInfo_00476f80(u8 *handle, u32 *info);
extern void *r5u_b12_imp_sceMpegRegistStream_00476d48(void *mpeg, s32 stream_id, s32 info);
extern void *r5u_b12_imp_sceMpegMallocAvcEsBuf_00476d98(void *mpeg);
extern s32 r5u_b12_imp_sceMpegInitAu_00476d30(void *mpeg, void *es_buf, void *au);
extern s32 r5u_b12_imp_sceMpegQueryAtracEsSize_00476de0(void *mpeg, s32 *es_size, s32 *out_size);
extern s32 r5u_b12_imp_sceMpegQueryPcmEsSize_00476db0(void *mpeg, s32 *es_size, s32 *out_size);

/* Shared string-slot helpers for the format parsers. */
typedef struct R5uB12StringRep R5uB12StringRep;
struct __attribute__((packed)) R5uB12StringRep {
    u32 length;
    u32 capacity;
    s32 refs;
    u8 chars[1];
};
extern u8 r5u_b12_data_00570fd0[];
extern u8 r5u_b12_data_00570fdc[];
extern const char r5u_b12_str_004aef34[];
extern const char r5u_b12_str_004aeffc[];
extern s32 r5u_b12_callee_0035c804(void *refs, s32 delta);
extern void r5u_b12_callee_0038142c(void *rep, void *alloc_tmp);
extern void r5u_b12_callee_003824ec(GT_PTR32(u8) *slot, u32 size);
extern const char *r5u_b12_callee_00377a50(const char *set, s32 ch);
extern s32 r5u_b12_callee_00373bfc(const char *text);
extern void r5u_b12_callee_00257b7c(const char *message);
extern void r5u_b12_callee_002579ec(void *slot);
extern void r5u_b12_callee_002585c0(void *slot, void *value);

static __inline__ R5uB12StringRep *r5u_b12_string_rep(u8 *text)
{
    return (R5uB12StringRep *)(text - 0xc);
}

static __inline__ s32 r5u_b12_isspace(s32 ch)
{
    return ch == 0x20 || ch == 0x0c || ch == 0x0a || ch == 0x0d || ch == 0x09 || ch == 0x0b;
}

static __inline__ s32 r5u_b12_isdigit(s32 ch)
{
    return (u32)(ch - 0x30) < 10;
}

static __inline__ void r5u_b12_release_string(u8 *text, u8 *alloc_tmp)
{
    R5uB12StringRep *rep;
    if (text == 0)
    {
        return;
    }
    rep = r5u_b12_string_rep(text);
    if ((u8 *)rep != r5u_b12_data_00570fd0 &&
        r5u_b12_callee_0035c804(&rep->refs, -1) < 1)
    {
        r5u_b12_callee_0038142c(rep, alloc_tmp);
    }
}

static __inline__ void r5u_b12_append_char(GT_PTR32(u8) *slot, s32 ch)
{
    R5uB12StringRep *rep;
    u32 newlen;
    u32 pos;
    rep = r5u_b12_string_rep(GT_LOAD_P(u8, *slot));
    newlen = rep->length + 1;
    if (rep->capacity < newlen || rep->refs > 0)
    {
        r5u_b12_callee_003824ec(slot, newlen);
        rep = r5u_b12_string_rep(GT_LOAD_P(u8, *slot));
    }
    pos = rep->length;
    rep->chars[pos] = (u8)ch;
    rep->refs = 0;
    rep->length = newlen;
    rep->chars[newlen] = 0;
}

static __inline__ s32 r5u_b12_parse_number(GT_PTR32(u8) *cursor_io, s32 first_digit, s32 *next_char, u8 *alloc_tmp)
{
    u8 *text GT_SLOT_INIT;
    u8 *cursor;
    s32 ch;
    s32 value;
    text = r5u_b12_data_00570fdc;
    cursor = GT_LOAD_P(u8, *cursor_io);
    ch = first_digit;
    for (;;)
    {
        r5u_b12_append_char((GT_PTR32(u8) *) &text, ch);
        ch = *cursor;
        if (ch == 0)
        {
            break;
        }
        cursor++;
        if (r5u_b12_isspace(ch))
        {
            do
            {
                ch = *cursor;
                cursor++;
            } while (r5u_b12_isspace(ch));
        }
        if (ch == 0 || !r5u_b12_isdigit(ch))
        {
            break;
        }
    }
    value = r5u_b12_callee_00373bfc((const char *)text);
    r5u_b12_release_string(text, alloc_tmp);
    GT_STORE_P(*cursor_io, cursor);
    *next_char = ch;
    return value;
}

/* 0x002a3464: format an argument list into a string. */
typedef struct R5uB12FmtVt_002a3464 R5uB12FmtVt_002a3464;
typedef struct R5uB12FmtObj_002a3464 R5uB12FmtObj_002a3464;
typedef u32 (*GtFn_R5uB12FmtVt_002a3464_f_7c)(R5uB12FmtObj_002a3464 *);
typedef void (*GtFn_R5uB12FmtVt_002a3464_f_84)(void *, R5uB12FmtObj_002a3464 *, u32);
struct R5uB12FmtVt_002a3464 {
    u8 pad_0[0x7c];
    GT_FNPTR32(GtFn_R5uB12FmtVt_002a3464_f_7c) f_7c;
    u8 pad_80[4];
    GT_FNPTR32(GtFn_R5uB12FmtVt_002a3464_f_84) f_84;
};
struct R5uB12FmtObj_002a3464 { GT_PTR32(R5uB12FmtVt_002a3464) f_0; };
extern void r5u_b12_callee_002a31cc(s32 reverse, void *object_slot, s32 count, void *out_text_slot);
extern void r5u_b12_callee_002a32cc(s32 code, void *object_slot, void *out_text_slot);
extern void r5u_b12_callee_002910d0(void *out_slot, u8 *text, u32 length, u32 mode);
void *r5u_b12_002a3464(void *out_slot, GT_PTR32(u8) *text_slot, GT_PTR32(void) *object_slot);

void r5u_b12_002c9ef0(R5uObj_002c9d14_value *self, void *source, void *param3);

/* 0x002a4168: decode the argument byte stream into an HArray. */
extern const char r5u_b12_str_004aef98[];
extern void r5u_b12_callee_00294a70(void *out);
extern void r5u_b12_callee_002a2cbc(void *out_slot, s32 reverse, GT_PTR32(u8) *cursor_slot, u8 *end, u32 count);
extern void r5u_b12_callee_002a2e38(s8 is_signed, s32 format, GT_PTR32(u8) *cursor_slot, void *array_slot);
extern void r5u_b12_callee_0038603c(void *vec, void *end, void *value);
extern void r5u_b12_callee_00272abc(void *dst, void *src);
typedef struct R5uB12BinVt_002a4168 R5uB12BinVt_002a4168;
typedef struct R5uB12BinObj_002a4168 R5uB12BinObj_002a4168;
typedef struct R5uB12Array_002a4168 R5uB12Array_002a4168;
typedef struct R5uB12ArraySlot_002a4168 R5uB12ArraySlot_002a4168;
typedef s32 (*GtFn_R5uB12BinVt_002a4168_f_d8)(R5uB12BinObj_002a4168 *);
typedef u8 *(*GtFn_R5uB12BinVt_002a4168_f_dc)(R5uB12BinObj_002a4168 *, s32);
struct R5uB12BinVt_002a4168 {
    u8 pad_0[0xd8];
    GT_FNPTR32(GtFn_R5uB12BinVt_002a4168_f_d8) f_d8;
    GT_FNPTR32(GtFn_R5uB12BinVt_002a4168_f_dc) f_dc;
};
struct R5uB12BinObj_002a4168 { GT_PTR32(R5uB12BinVt_002a4168) f_0; };
struct R5uB12Array_002a4168 {
    u8 pad_0[0x14];
    GT_PTR32(u8) f_14;
    GT_PTR32(u8) f_18;
    GT_PTR32(u8) f_1c;
};
struct R5uB12ArraySlot_002a4168 { GT_PTR32(R5uB12Array_002a4168) f_0; };
void *r5u_b12_002a4168(R5uB12ArraySlot_002a4168 *array_slot, GT_PTR32(u8) *text_slot, GT_PTR32(void) *object_slot);

/* 0x002aae04: dump an MDeclValue's module tree into an MDumpModule. */
extern u8 r5u_b12_data_004f2ed8[];
extern u8 r5u_b12_data_004d1e30[];
extern u8 r5u_b12_data_004d1e58[];
extern u8 r5u_b12_data_004d1e80[];
extern const char r5u_b12_str_004af9a4[];
extern const char r5u_b12_str_004af9cc[];
extern const char r5u_b12_str_004af9d8[];
extern void r5u_b12_callee_00257a78(void *dst_slot, void *src_slot);
extern void r5u_b12_callee_00257ab8(void *dst_slot, void *src_slot);
extern void r5u_b12_callee_00257ad8(void *dst_slot, void *value);
extern void *r5u_b12_callee_00257c20(u32 size, u32 align);
extern void r5u_b12_callee_00257c54(void *object, u32 size, u32 align);
extern void r5u_b12_callee_00257828(void *object);
extern void r5u_b12_callee_002aa20c(void *dst_slot, void *src_slot);
extern void r5u_b12_callee_002aa214(void *dst_slot, void *src_slot);
extern void r5u_b12_callee_002aa358(void *out_slot, void *object);
extern void r5u_b12_callee_002b2f54(void *dst_slot, void *src_slot);
extern void r5u_b12_callee_002b2f6c(void *dst_slot, void *src_slot);
extern void r5u_b12_callee_002b30ec(void *dump_module, void *value_slot);
extern void *r5u_b12_callee_0035b100(void *node);
extern void r5u_b12_callee_00358078(void *node, void *head);
extern void r5u_b12_callee_00358094(void *node);
extern void r5u_b12_callee_00381eb8(void *out_slot, void *text, void *scratch);
extern void r5u_b12_callee_00384f44(void *dst_slot, void *src_slot);
extern void r5u_b12_callee_004316c8(void *vec, void *end, void *value);
extern void r5u_b12_callee_00431c80(void *begin, void *end, void *extra);
extern void r5u_b12_callee_004326e8(void *begin, void *end, s32 depth, void *extra);

typedef struct R5uB12Key_002aae04 R5uB12Key_002aae04;
typedef struct R5uB12TreeNode_002aae04 R5uB12TreeNode_002aae04;
typedef struct R5uB12Entry_002aae04 R5uB12Entry_002aae04;
typedef struct R5uB12MDecl_002aae04 R5uB12MDecl_002aae04;
typedef struct R5uB12DumpModule_002aae04 R5uB12DumpModule_002aae04;
typedef struct R5uB12DumpValue_002aae04 R5uB12DumpValue_002aae04;
typedef struct R5uB12ListNode_002aae04 R5uB12ListNode_002aae04;
typedef struct R5uB12ListHead_002aae04 R5uB12ListHead_002aae04;
typedef struct R5uB12Vt_002aae04 R5uB12Vt_002aae04;
typedef struct R5uB12Obj_002aae04 R5uB12Obj_002aae04;

struct R5uB12Key_002aae04 {
    u32 f_0;
    GT_PTR32(u8) f_4;
};
struct R5uB12TreeNode_002aae04 {
    u8 pad_0[0x10];
    GT_PTR32(R5uB12Key_002aae04) f_10;
    GT_PTR32(void) f_14;
};
struct R5uB12Entry_002aae04 {
    GT_PTR32(u8) f_0;
    GT_PTR32(void) f_4;
    u8 f_8;
    u8 pad_9[3];
};
struct R5uB12MDecl_002aae04 {
    u8 pad_0[0x14];
    s32 f_14;
    u8 pad_18[0x10];
    u32 f_28;
    u32 f_2c;
    GT_PTR32(void) f_30;
    u32 f_34;
    u32 f_38;
    GT_PTR32(u8) f_3c;
    GT_PTR32(u8) f_40;
    GT_PTR32(u8) f_44;
};
struct R5uB12DumpModule_002aae04 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
    u8 f_10;
    u8 pad_11[3];
    GT_PTR32(void) f_14;
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
};
struct R5uB12DumpValue_002aae04 {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
    GT_PTR32(void) f_c;
    u8 f_10;
    u8 pad_11[3];
    GT_PTR32(void) f_14;
};
struct R5uB12ListNode_002aae04 {
    u8 pad_0[8];
    GT_PTR32(void) f_8;
};
struct R5uB12ListHead_002aae04 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
};
typedef void (*GtFn_R5uB12Vt_002aae04_f_20)(void *, void *, void *);
struct R5uB12Vt_002aae04 {
    u8 pad_0[0x20];
    GT_FNPTR32(GtFn_R5uB12Vt_002aae04_f_20) f_20;
};
struct R5uB12Obj_002aae04 {
    GT_PTR32(R5uB12Vt_002aae04) f_0;
};
void *r5u_b12_002aae04(void *out_slot, R5uB12MDecl_002aae04 *decl, R5uB12ListHead_002aae04 *head);

/* 0x0029a8e8: printf-style format engine over an output object. */
typedef struct R5uB12Bits64_0029a8e8 R5uB12Bits64_0029a8e8;
typedef struct R5uB12Printf_0029a8e8 R5uB12Printf_0029a8e8;
typedef struct R5uB12PrintfVt_0029a8e8 R5uB12PrintfVt_0029a8e8;
struct R5uB12Bits64_0029a8e8 { u32 lo; u32 hi; };
typedef s32 (*GtFn_R5uB12PrintfVt_0029a8e8_f_8)(R5uB12Printf_0029a8e8 *);
typedef u64 (*GtFn_R5uB12PrintfVt_0029a8e8_f_c)(R5uB12Printf_0029a8e8 *);
typedef u64 (*GtFn_R5uB12PrintfVt_0029a8e8_f_14)(R5uB12Printf_0029a8e8 *);
typedef void (*GtFn_R5uB12PrintfVt_0029a8e8_f_18)(void *, R5uB12Printf_0029a8e8 *);
typedef s32 (*GtFn_R5uB12PrintfVt_0029a8e8_f_1c)(R5uB12Printf_0029a8e8 *, s32);
typedef s32 (*GtFn_R5uB12PrintfVt_0029a8e8_f_24)(R5uB12Printf_0029a8e8 *, const void *, s32);
struct R5uB12PrintfVt_0029a8e8 {
    u8 pad_0[8];
    GT_FNPTR32(GtFn_R5uB12PrintfVt_0029a8e8_f_8) f_8;
    GT_FNPTR32(GtFn_R5uB12PrintfVt_0029a8e8_f_c) f_c;
    u32 pad_10;
    GT_FNPTR32(GtFn_R5uB12PrintfVt_0029a8e8_f_14) f_14;
    GT_FNPTR32(GtFn_R5uB12PrintfVt_0029a8e8_f_18) f_18;
    GT_FNPTR32(GtFn_R5uB12PrintfVt_0029a8e8_f_1c) f_1c;
    u32 pad_20;
    GT_FNPTR32(GtFn_R5uB12PrintfVt_0029a8e8_f_24) f_24;
};
struct R5uB12Printf_0029a8e8 {
    GT_PTR32(R5uB12PrintfVt_0029a8e8) f_0;
    GT_PTR32(u8) f_4_start;
    GT_PTR32(u8) f_8_cursor;
    u32 f_c_flags;
    s32 f_10_width;
    s32 f_14_precision;
    s32 f_18_length;
    s32 f_1c_count;
};
extern const R5uB12Bits64_0029a8e8 r5u_b12_data_0048f940[];
extern const R5uB12Bits64_0029a8e8 r5u_b12_data_0048fd10[];
extern const char r5u_b12_data_0048ba70[];
extern const char r5u_b12_data_0048ba80[];
extern const char r5u_b12_data_0048ba90[];
extern const char r5u_b12_data_0048baa0[];
extern u8 *r5u_b12_callee_00331ed0(u8 *text, s32 ch);
extern s32 r5u_b12_callee_0029a880(GT_PTR32(u8) *cursor);
extern void r5u_b12_callee_003815e0(void *dst_slot, void *src_slot);
extern void r5u_b12_callee_00384ff8(void *slot);
extern s32 r5u_b12_callee_0042c3c4(s32 *value, s32 divisor);
extern s32 r5u_b12_callee_0042c29c(void *value, u32 param2, u32 div_lo, u32 div_hi);
extern s32 r5u_b12_callee_00331f60(const char *text);
extern void r5u_b12_callee_003864c0(void *slot, const char *text, u32 length);
extern s32 r5u_b12_callee_00325070(u32 low, u32 high);
s32 r5u_b12_0029a8e8(R5uB12Printf_0029a8e8 *out, u8 *text);

#endif
