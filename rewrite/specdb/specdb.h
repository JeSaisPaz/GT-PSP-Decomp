/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - SpecDB (GTDB tables, GTID indices,
 * GTST string tables, GTST v2 record indices) and the MSpecDB Adhoc natives,
 * readable rewrite.
 *
 * ELF addresses are the original EBOOT virtual addresses.  Readable names are
 * macros over the Ghidra registry symbols so the same text is both port source
 * and checked unit.
 */
#ifndef GT_SPECDB_H
#define GT_SPECDB_H

#include "../include/gt_types.h"

#define GT_MAGIC_GTDB 0x42445447u /* "GTDB" little-endian */
#define GT_MAGIC_GTID 0x44495447u /* "GTID" */
#define GT_MAGIC_GTST 0x54535447u /* "GTST" */
#define GT_MAGIC_DINF 0x464E4944u /* "DINF" DISABLED_CAR marker */

/* Little-endian unaligned reads from on-disc byte buffers (no pointer casts). */
#define spec_rd16(p) ((u16)((u32)(p)[0] | ((u32)(p)[1] << 8)))
#define spec_rd32(p) ((u32)(p)[0] | ((u32)(p)[1] << 8) | \
                      ((u32)(p)[2] << 16) | ((u32)(p)[3] << 24))
#define spec_wr32(p, v) do { \
    u32 spec_v = (v); \
    (p)[0] = (u8)spec_v; (p)[1] = (u8)(spec_v >> 8); \
    (p)[2] = (u8)(spec_v >> 16); (p)[3] = (u8)(spec_v >> 24); \
} while (0)

#define GT_SPECDB_TABLES 44       /* 0x2c data/index table slots */
#define GT_SPECDB_PATH_CAP 128    /* char path[128] in the DB and GTST v2 objects */
#define GT_SPECDB_CACHE_SLOTS 3   /* GTDB row cache slots */
#define GT_SPECDB_CACHE_SLOTS_V2 10 /* GTST v2 mode1 row cache slots */
#define GT_SPECDB_PLATFORMS 9     /* japanese..korean language names */
#define GT_SPECDB_DATA_VERSION 0xB01u /* 2817: GT_PSP_JP2817 and tbi headers */

/* ---- on-disc formats (little-endian, fixed width) ---------------------- */

typedef struct GtSpecDbtHeader {
    u32 magic;        /* +0x00 GTDB */
    u16 flags;        /* +0x04 bit0 = compressed symbol tables; bit1 on CAR_NAME_* (unused by code) */
    u16 header_units; /* +0x06 always 8 */
    u32 row_count;    /* +0x08 */
    u32 row_size;     /* +0x0c bytes per decoded row */
} GtSpecDbtHeader;
_Static_assert(sizeof(GtSpecDbtHeader) == 16, "GTDB header");

typedef struct GtSpecDbtEntry {
    u32 key;          /* +0x00 row key (sorted ascending) */
    u32 row_offset;   /* +0x04 from row_base (after compression tables) */
} GtSpecDbtEntry;
_Static_assert(sizeof(GtSpecDbtEntry) == 8, "GTDB row index entry");

typedef struct GtSpecDbtCode { /* 8-byte codebook entry, tail + 0x208 */
    u8 width;         /* +0x00 code length in bits (9..16 observed) */
    u8 symbol;        /* +0x01 output descriptor byte index */
    u16 pad;          /* +0x02 always 0 */
    u32 value;        /* +0x04 LSB-first code bits */
} GtSpecDbtCode;
_Static_assert(sizeof(GtSpecDbtCode) == 8, "GTDB codebook entry");

typedef struct GtSpecIdiHeader {
    u32 magic;        /* +0x00 GTID */
    u32 count;        /* +0x04 number of name -> row-key entries */
    u32 reserved;     /* +0x08 always 0 */
    u32 table_id;     /* +0x0c data table index 0..43, or -1 for lookup-only tables */
} GtSpecIdiHeader;
_Static_assert(sizeof(GtSpecIdiHeader) == 16, "GTID header");

typedef struct GtSpecIdiEntry {
    u32 string_offset; /* +0x00 offset from string block start to u16 length prefix */
    u32 row_key;       /* +0x04 GTDB row key */
} GtSpecIdiEntry;
_Static_assert(sizeof(GtSpecIdiEntry) == 8, "GTID entry");

typedef struct GtSpecSdbHeader { /* GTST v1 (.sdb) */
    u32 magic;        /* +0x00 GTST */
    u32 count;        /* +0x04 string records */
    u32 version;      /* +0x08 always 1 */
    u32 flags;        /* +0x0c always 0 */
} GtSpecSdbHeader;
_Static_assert(sizeof(GtSpecSdbHeader) == 16, "GTST v1 header");

typedef struct GtSpecTbiHeader { /* GTST v2 (.tbi) header, mode 2 observed */
    u32 magic;        /* +0x00 GTST */
    u32 reserved;     /* +0x04 always 0 */
    u32 mode;         /* +0x08 2 in both disc files; code handles 1 (inline/compressed) too */
    u32 flags;        /* +0x0c low nibble 1 => row cache; 0 on disc */
    u32 reserved2;    /* +0x10 always -1 */
    u32 count;        /* +0x14 entries */
    u32 max_record_size; /* +0x18 largest data record (0x58 RaceInfo, 0x688 PartsInfo) */
    u32 data_version; /* +0x1c 0xb01 */
} GtSpecTbiHeader;
_Static_assert(sizeof(GtSpecTbiHeader) == 32, "GTST v2 header");

typedef struct GtSpecTbiEntry2 { /* mode 2 index entry */
    u32 key;          /* +0x00 sorted ascending */
    u32 data_offset;  /* +0x04 into external .tbd data blob */
    u32 data_length;  /* +0x08 */
    u32 reserved;     /* +0x0c always 0 */
} GtSpecTbiEntry2;
_Static_assert(sizeof(GtSpecTbiEntry2) == 16, "GTST v2 mode 2 entry");

typedef struct GtSpecTbiEntry1 { /* mode 1 index entry */
    u32 key;          /* +0x00 */
    u32 data_offset;  /* +0x04 into inline blob */
} GtSpecTbiEntry1;
_Static_assert(sizeof(GtSpecTbiEntry1) == 8, "GTST v2 mode 1 entry");

/* GTST v1 string record at table_end + offset: u16 len (incl NUL), len bytes, pad to 2. */

/* ---- runtime object layouts (32-bit guest layout; pointers differ on x64) */

typedef void (*GtFn_GtSpecVtbl_dtor)(void *);
typedef void (*GtFn_GtSpecVtbl_delete_fn)(void *);
typedef struct GtSpecVtbl {
    GT_FNPTR32(GtFn_GtSpecVtbl_dtor) dtor;
    GT_FNPTR32(GtFn_GtSpecVtbl_delete_fn) delete_fn;
} GtSpecVtbl;

/* GTST v1 table (12 bytes): vtable + loaded buffer pointer + byte size */
typedef struct GtSpecStrTable {
    GT_PTR32(const GtSpecVtbl) vtbl;
    GT_PTR32(const u8) buffer;
    u32 size;
} GtSpecStrTable;

/* GTID index (12 bytes): vtable + loaded buffer pointer + byte size */
typedef struct GtSpecIdTable {
    GT_PTR32(const GtSpecVtbl) vtbl;
    GT_PTR32(const u8) buffer;
    u32 size;
} GtSpecIdTable;

/* GtSpecCache: 0x3c bytes (GTDB +0x28, GTST v2 +0xa0) */
typedef struct GtSpecCache {
    GT_PTR32(const GtSpecVtbl) vtbl; /* +0x00 */
    u32 item_size;  /* +0x04 requested row size */
    u32 slot_count; /* +0x08 */
    u32 slot_stride;/* +0x0c align8(item_size) + 0x18 */
    GT_PTR32(u8) storage;    /* +0x10 slots; slot = key,age,index,pad,data[align8(item_size)] */
    u32 lock[10];   /* +0x14 GtLwMutex (0x28 bytes) */
} GtSpecCache;
#if defined(__mips__)
_Static_assert(sizeof(GtSpecCache) == 0x3c, "row cache layout");
#endif

/* GTDB table object: 100 bytes */
typedef struct GtSpecDataTable {
    GT_PTR32(const GtSpecVtbl) vtbl; /* +0x00 */
    GT_PTR32(u8) file;               /* +0x04 entire loaded .dbt buffer (freed via free()) */
    u32 size;               /* +0x08 loaded byte size, -1 after failed load */
    GT_PTR32(const u8) entries;      /* +0x0c buffer + 0x10 */
    GT_PTR32(const u8) symbol_header; /* +0x10 tail after row index [A1][codebook_count] */
    GT_PTR32(const u8) direct_table; /* +0x14 tail + 8 (256 x {symbol,width}) */
    GT_PTR32(const u8) codebook;     /* +0x18 tail + 0x208, codebook_count entries */
    GT_PTR32(const u8) templates_header; /* +0x1c second table header [A2][template_count] */
    GT_PTR32(const u8) templates;    /* +0x20 header + 8 */
    GT_PTR32(const u8) row_base;     /* +0x24 second header + A2 */
    GtSpecCache cache;      /* +0x28 */
} GtSpecDataTable;

/* GTST v2 object: 0xdc bytes */
typedef struct GtSpecTbiTable {
    GT_PTR32(const GtSpecVtbl) vtbl; /* +0x00 */
    GT_PTR32(const u8) file;         /* +0x04 loaded .tbi buffer */
    GT_PTR32(const u8) entries;      /* +0x08 file + 0x20 */
    GT_PTR32(const u8) entries_end;  /* +0x0c */
    GT_PTR32(const u8) lookup_table; /* +0x10 mode1: entries_end + 8 */
    GT_PTR32(const u8) code_list;    /* +0x14 mode1: entries_end + 0x208 */
    GT_PTR32(const u8) data_header;  /* +0x18 mode1: entries_end + A1 */
    GT_PTR32(u8) data_blob;          /* +0x1c external .tbd buffer */
    char data_path[GT_SPECDB_PATH_CAP]; /* +0x20 */
    GtSpecCache cache;      /* +0xa0 */
} GtSpecTbiTable;

/* SpecDB singleton: 0x3ac bytes */
typedef struct GtSpecDb {
    GT_PTR32(const GtSpecVtbl) vtbl; /* +0x00 */
    u32 total_size;         /* +0x04 accumulated table sizes */
    s32 language;           /* +0x08 index into platform language names, -1 unset */
    char path[GT_SPECDB_PATH_CAP]; /* +0x0c e.g. "specdb/GT_PSP_JP2817/" */
    GT_PTR32(GtSpecIdTable) id_tables[44];   /* +0x08c */
    GT_PTR32(GtSpecDataTable) data_tables[44]; /* +0x13c */
    GT_PTR32(GtSpecStrTable) unistr; /* +0x1ec UnistrDB.sdb */
    GT_PTR32(GtSpecStrTable) strdb;  /* +0x1f0 <lang>_StrDB.sdb */
    GtSpecTbiTable parts_info; /* +0x1f4 */
    GtSpecTbiTable race_info;  /* +0x2d0 */
} GtSpecDb;

/* Internal file descriptor (0x3c bytes on the 32-bit target, constructed by
 * the generic file subsystem at 0x00308e58/0x0030ac60/0x0030c204/0x0030c170). */
typedef struct GtSpecFileDesc {
    u32 field_00; /* +0x00 */
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 size;     /* +0x10 */
    u32 field_14; /* +0x14 */
    u32 field_18;
    u32 field_1c;
    GT_PTR32(u8) buffer;   /* +0x20 loaded file bytes from 0x30c204 */
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
} GtSpecFileDesc;
#if defined(__mips__)
_Static_assert(sizeof(GtSpecFileDesc) == 0x3c, "file descriptor 32-bit layout");
_Static_assert(sizeof(GtSpecDb) == 0x3ac, "SpecDB object layout");
_Static_assert(sizeof(GtSpecTbiTable) == 0xdc, "GTST v2 object layout");
_Static_assert(sizeof(GtSpecDataTable) == 0x64, "GTDB object layout");
#endif

/* ---- function registry: readable name -> original EBOOT symbol -------- */

#define specdb_destroy_global        FUN_001323bc
#define specdb_get_global            FUN_001323fc
#define specdb_data_version          FUN_00132408
#define specdb_version_dir           FUN_00132410
#define specdb_system_language_name  FUN_0013241c
#define specdb_is_lazy_language      FUN_00132498
#define specdb_code_from_key         FUN_001324ac
#define specdb_find_string_by_key    FUN_0013251c
#define specdb_read_row_by_key       FUN_00132544
#define specdb_code_table            FUN_0013256c
#define specdb_code_row              FUN_00132578
#define specdb_read_row_by_code      FUN_00132584
#define specdb_find_string_by_code   FUN_001325f8
#define specdb_count_rows_by_code    FUN_0013265c
#define specdb_id_table              FUN_001326ec
#define specdb_language_name         FUN_001326fc
#define specdb_is_japanese           FUN_00132718
#define specdb_read_race_info        FUN_00132748
#define specdb_row_exists            FUN_00132894
#define specdb_row_exists_by_code    FUN_001328dc
#define specdb_language_select       FUN_00132944
#define specdb_reload_language       FUN_00132a00
#define specdb_init_default_language FUN_00132c58
#define specdb_ctor                  FUN_00132c84
#define specdb_ctor_reset            FUN_00132d20
#define specdb_create_global         FUN_00132dbc
#define specdb_dtor                  FUN_00132df4
#define specdb_dtor_reset            FUN_00132ed0
#define specdb_delete                FUN_00132fac
#define specdb_load_parts_info_index FUN_00133098
#define specdb_load_race_info_index  FUN_001331b0
#define specdb_max_language_file_size FUN_001332c8
#define specdb_load_strdb_table      FUN_00133460
#define specdb_load_id_table         FUN_00133574
#define specdb_load_gtdb_table       FUN_0013369c
#define specdb_reload_language_tables FUN_001337c4
#define specdb_set_language          FUN_001338d4
#define specdb_read_parts_info       FUN_00133918
#define specdb_can_copy_disable      FUN_00133a60
#define specdb_alloc4_thunk          FUN_00133af4
#define specdb_alloc_align_thunk     FUN_00133afc
#define specdb_free_thunk            FUN_00133b04
#define gtst_v1_valid_magic          FUN_00133b0c
#define gtst_v1_ctor                 FUN_00133b44
#define gtst_v1_dtor                 FUN_00133b8c
#define gtst_v1_delete               FUN_00133bb8
#define gtst_v1_load_path            FUN_00133bfc
#define gtst_v1_load_buffer          FUN_00133ca0
#define gtst_v1_string_by_index      FUN_00133d90
#define gtid_valid_magic             FUN_00133dcc
#define gtid_ctor                    FUN_00133e04
#define gtid_dtor                    FUN_00133e4c
#define gtid_delete                  FUN_00133e78
#define gtid_load_path               FUN_00133ebc
#define gtid_load_buffer             FUN_00133f60
#define gtid_string_by_row_key       FUN_00134018
#define gtid_compare_key_at          FUN_00134088
#define gtid_find_key_index          FUN_001340d8
#define gtid_row_key_by_string       FUN_00134188
#define gtid_compare_key_at_len      FUN_00134260
#define gtdb_decode_symbol           FUN_001342b0
#define gtdb_decode_symbol_byte      FUN_001343e4
#define gtdb_decode_descriptor       FUN_00134428
#define gtdb_ctor                    FUN_001344f8
#define gtdb_ctor2                   FUN_00134554
#define gtdb_dtor                    FUN_001345b0
#define gtdb_dtor2                   FUN_001345f4
#define gtdb_delete                  FUN_00134638
#define gtdb_find_key_index          FUN_00134684
#define gtdb_find_key_first          FUN_001346dc
#define gtdb_count_key               FUN_00134770
#define gtdb_expand_descriptor       FUN_00134808
#define gtdb_decode_row              FUN_00134940
#define gtdb_read_row_by_index       FUN_00134984
#define gtdb_init_layout             FUN_00134aa4
#define gtdb_load_buffer             FUN_00134b0c
#define gtdb_load_path               FUN_00134bec
#define gtdb_read_row_by_key         FUN_00134cb4
#define gtdb_file_desc_path          FUN_00134dc8
#define specdb_free2_thunk           FUN_00134e48
#define gtst_v2_clear_ptrs           FUN_00134e50
#define gtst_v2_ctor                 FUN_00134e68
#define gtst_v2_ctor2                FUN_00134eac
#define gtst_v2_entry_ptr            FUN_00134ef0
#define gtst_v2_release_file         FUN_00134f18
#define gtst_v2_release_data         FUN_00134f50
#define gtst_v2_dtor                 FUN_00134f88
#define gtst_v2_dtor2                FUN_00134fcc
#define gtst_v2_dtor3                FUN_00135008
#define spec_file_load_checked       FUN_00135044
#define gtst_v2_alloc_file_buffer    FUN_00135178
#define gtst_v2_load_data_path       FUN_001351f4
#define gtst_v2_decode_symbol        FUN_0013523c
#define gtst_v2_decode_symbol_byte   FUN_00135370
#define gtst_v2_decode_descriptor    FUN_001353b4
#define gtst_v2_load_data_buffer     FUN_00135484
#define gtst_v2_data_probe           FUN_001355c0
#define gtst_v2_template_ptr         FUN_001356d8
#define gtst_v2_expand_descriptor    FUN_001356f8
#define gtst_v2_decode_row           FUN_00135828
#define gtst_v2_entry_offset         FUN_00135898
#define gtst_v2_entry_key            FUN_001358dc
#define gtst_v2_find_key_index       FUN_00135920
#define gtst_v2_find_key_first       FUN_001359b8
#define gtst_v2_count_key            FUN_00135a50
#define gtst_v2_init_layout          FUN_00135ae8
#define gtst_v2_init_cache           FUN_00135bc0
#define gtst_v2_load_buffer          FUN_00135bf4
#define gtst_v2_load_path            FUN_00135d50
#define gtst_v2_read_row             FUN_00135db8
#define gtst_v2_read_row_by_key      FUN_00135f10
#define gtst_cache_lock              FUN_00135f4c
#define gtst_cache_unlock            FUN_00135f54
#define gtst_cache_ctor              FUN_00135fa4
#define gtst_cache_dtor              FUN_00135fec
#define gtst_cache_delete            FUN_0013602c
#define gtst_cache_dtor2             FUN_00136068
#define gtst_cache_dtor3             FUN_0013609c
#define gtst_cache_slot_key          FUN_001360d0
#define gtst_cache_slot_age          FUN_00136104
#define gtst_cache_touch             FUN_0013613c
#define gtst_cache_find              FUN_00136174
#define gtst_cache_pick              FUN_00136210
#define gtst_cache_clear             FUN_001362ac
#define gtst_cache_init              FUN_0013631c
#define gtst_cache_slot_index        FUN_001363a4
#define gtst_cache_slot_data         FUN_001363dc
#define gtst_cache_get_by_key        FUN_00136414
#define gtst_cache_put               FUN_001364ac
#define gtst_cache_find_by_pair      FUN_0013655c
#define gtst_cache_get_by_pair       FUN_0013661c

#define mspecdb_finalize             FUN_000363d4
#define mspecdb_extract_code_pair    FUN_000363dc
#define mspecdb_load_menu_info       FUN_0003645c
#define mspecdb_unload_menu_info     FUN_0003649c
#define mspecdb_register_class       fn_str_finalize_000364d8
#define mspecdb_initialize           FUN_00037600
#define mspecdb_initialize_impl      FUN_000376d4
#define mspecdb_helper_377f8         FUN_000377f8
#define mspecdb_helper_37820         FUN_00037820
#define mspecdb_helper_37848         FUN_00037848
#define mspecdb_helper_37950         FUN_00037950
#define mspecdb_get_data_version     FUN_00037a58
#define mspecdb_get_version_dir      FUN_00037aa0
#define mspecdb_get_data_dir         FUN_00037b48
#define mspecdb_is_exist_id          FUN_00037b54
#define mspecdb_get_car_label        FUN_00037bd8
#define mspecdb_get_car_label_count  FUN_00037d04
#define mspecdb_get_car_label_by_index FUN_00037d4c
#define mspecdb_get_car_code_list    FUN_00037e74
#define mspecdb_get_car_code         FUN_00037f90
#define mspecdb_get_car_code_by_index FUN_00037fe8
#define mspecdb_get_car_name         FUN_000380bc
#define mspecdb_get_car_short_name   FUN_000381c8
#define mspecdb_get_car_variation    FUN_000382fc
#define mspecdb_get_car_color_name   FUN_00038390
#define mspecdb_get_car_color_rgb    FUN_000384b4
#define mspecdb_get_car_drivetrain   FUN_000385bc
#define mspecdb_can_show_catalog_ps  FUN_00038758
#define mspecdb_get_car_catalog_ps   FUN_000387ec
#define mspecdb_get_car_catalog_ps_rpm FUN_00038988
#define mspecdb_get_car_catalog_tq   FUN_00038b34
#define mspecdb_get_car_catalog_tq_rpm FUN_00038cc8
#define mspecdb_get_car_catalog_ms   FUN_00038e74
#define mspecdb_get_car_catalog_length FUN_00038ffc
#define mspecdb_get_car_catalog_height FUN_00039184
#define mspecdb_get_car_catalog_width FUN_0003930c
#define mspecdb_get_car_catalog_displacement FUN_00039494
#define mspecdb_get_car_model_code   FUN_00039648
#define mspecdb_get_car_variation_flag FUN_0003973c
#define mspecdb_get_car_country     FUN_00039800
#define mspecdb_get_car_year        FUN_000398c8
#define mspecdb_get_car_price       FUN_00039928
#define mspecdb_get_car_sell_price  FUN_00039988
#define mspecdb_get_car_category    FUN_000399e8
#define mspecdb_car_code_64         FUN_00039a48
#define mspecdb_get_index_by_car_label FUN_00039acc
#define mspecdb_get_index_by_car_code FUN_00039b94
#define mspecdb_get_index_by_course_code FUN_00039c54
#define mspecdb_get_maker_code      FUN_00039cd8
#define mspecdb_get_maker_label     FUN_00039db8
#define mspecdb_get_tuner_code      FUN_00039e98
#define mspecdb_get_tuner_label     FUN_00039f78
#define mspecdb_tuner_code_to_label FUN_0003a058
#define mspecdb_tuner_label_to_code FUN_0003a228
#define mspecdb_get_course_label_list FUN_0003a3e0
#define mspecdb_get_course_label    FUN_0003a534
#define mspecdb_get_course_code_list FUN_0003a6b0
#define mspecdb_get_course_code     FUN_0003a7cc
#define mspecdb_course_code_64      FUN_0003a924
#define mspecdb_get_race_code       FUN_0003a9a8
#define mspecdb_get_race_label      FUN_0003ab00
#define mspecdb_get_race_spec       FUN_0003ac3c
#define mspecdb_create_cars_randomly FUN_0003ad54
#define mspecdb_get_course_in_raceset FUN_0003b10c
#define mspecdb_get_number_of_laps_in_raceset FUN_0003b1fc
#define mspecdb_get_prize_in_raceset FUN_0003b2e8
#define mspecdb_get_race_code_from_car FUN_0003b40c
#define mspecdb_helper_get_car_label_list FUN_0003b508
#define mspecdb_get_cars_in_raceset FUN_0003b654
#define mspecdb_get_opponent_cars    FUN_0003b73c
#define mspecdb_get_course_max_entry FUN_0003b8e8
#define mspecdb_get_course_condition FUN_0003b948
#define mspecdb_get_car_label_list   FUN_0003b9a8
#define mspecdb_get_car_label_list_by_tuner_label FUN_0003bb1c
#define mspecdb_find_car_code_by_engine_sound_id FUN_0003bd7c
#define mspecdb_get_maker_label_list FUN_0003bf50
#define mspecdb_get_maker_label_list_pair FUN_0003c0b4
#define mspecdb_get_maker_size      FUN_0003c278
#define mspecdb_get_tuner_id         FUN_0003c2c8
#define mspecdb_get_tuner_label_list FUN_0003c390
#define mspecdb_get_tuner_label_list_pair FUN_0003c4f4
#define mspecdb_get_tuner_index      FUN_0003c6b8
#define mspecdb_get_tuner_size       FUN_0003c780
#define mspecdb_get_code_hash        FUN_0003c7d0
#define mspecdb_check_generic_flag   FUN_0003c85c
#define mspecdb_get_course_layout_count FUN_0003ca0c
#define mspecdb_extract_table_number FUN_0003cc7c
#define mspecdb_extract_id           FUN_0003cd00
#define mspecdb_get_tuner_car_label_count FUN_0003cd84
#define mspecdb_can_run              FUN_0003cf04
#define mspecdb_is_dirt              FUN_0003cfa8
#define mspecdb_get_maker_car_code_list FUN_0003d00c
#define mspecdb_get_tuner_car_code_list FUN_0003d25c
#define mspecdb_get_tuner_car_label_list FUN_0003d4ac

/* ---- core prototypes --------------------------------------------------- */
/* original globals in the EBOOT data segment */
#define specdb_singleton_004ee98c      DAT_004ee98c
#define specdb_language_override_004d9dac DAT_004d9dac
#define specdb_language_names_004d9e0c PTR_s_japanese_004d9e0c
#define specdb_system_languages_004d9db0 PTR_s_american_004d9db0
#define specdb_table_names_004d9e40    PTR_s_GENERIC_CAR_004d9e40
#define specdb_lazy_table_004d9e34     DAT_004d9e34
extern GT_PTR32(GtSpecDb) DAT_004ee98c;
extern s32 specdb_language_override_004d9dac;
extern GT_PTR32(const char) PTR_s_japanese_004d9e0c[9];
extern GT_PTR32(const char) PTR_s_GENERIC_CAR_004d9e40[44];
typedef struct GtSpecSystemLanguage {
    GT_PTR32(const char) name;
    s32 id;
} GtSpecSystemLanguage;
extern const GtSpecSystemLanguage specdb_system_languages_004d9db0[];
extern const u32 specdb_lazy_table_004d9e34;
extern const GtSpecVtbl specdb_vtable_004c27b8[];
extern const GtSpecVtbl specdb_vtable_gtst_v1_004c27c8[];
extern const GtSpecVtbl specdb_vtable_gtid_004c27d8[];
extern const GtSpecVtbl specdb_vtable_gtdb_004c27e8[];
extern const GtSpecVtbl specdb_vtable_gtst_v2_004c27f8[];
extern const GtSpecVtbl specdb_vtable_cache_004c2808[];

void specdb_destroy_global(void);
GtSpecDb *specdb_get_global(void);
u32 specdb_data_version(void);
const char *specdb_version_dir(void);
const char *specdb_system_language_name(GtSpecDb *db, s32 language_id);
u32 specdb_is_lazy_language(GtSpecDb *db, s32 table);
u64 specdb_code_from_key(GtSpecDb *db, const char *key, u32 table);
const char *specdb_find_string_by_key(GtSpecDb *db, u32 row_key, u32 table);
u32 specdb_read_row_by_key(GtSpecDb *db, u32 row_key, u32 table, void *out);
u32 specdb_code_table(GtSpecDb *db, u64 code);
u32 specdb_code_row(GtSpecDb *db, u64 code);
u32 specdb_read_row_by_code(GtSpecDb *db, u64 code, void *out);
const char *specdb_find_string_by_code(GtSpecDb *db, u64 code);
s32 specdb_count_rows_by_code(GtSpecDb *db, u64 code);
GtSpecIdTable *specdb_id_table(GtSpecDb *db, u32 table);
const char *specdb_language_name(GtSpecDb *db);
u32 specdb_is_japanese(GtSpecDb *db);
void *specdb_read_race_info(GtSpecDb *db, u64 code, u32 *out_size);
u32 specdb_row_exists(GtSpecDb *db, u32 row_key, u32 table);
u32 specdb_row_exists_by_code(GtSpecDb *db, u64 code);
void specdb_language_select(GtSpecDb *db, const char *name);
void specdb_reload_language(GtSpecDb *db, const char *name);
u32 specdb_max_language_file_size(GtSpecDb *db, const char *prefix, const char *suffix);
void specdb_init_default_language(GtSpecDb *db, s32 platform_id);
void specdb_ctor(GtSpecDb *db);
void specdb_ctor_reset(GtSpecDb *db);
void specdb_create_global(void);
u32 specdb_dtor(GtSpecDb *db);
u32 specdb_dtor_reset(GtSpecDb *db);
void specdb_delete(GtSpecDb *db);
u32 specdb_load_parts_info_index(GtSpecDb *db);
u32 specdb_load_race_info_index(GtSpecDb *db);
u32 specdb_load_gtdb_table(GtSpecDb *db, u32 table);
u32 specdb_load_strdb_table(GtSpecDb *db);
u32 specdb_load_id_table(GtSpecDb *db, u32 table);
void specdb_reload_language_tables(GtSpecDb *db, const char *dir);
void specdb_set_language(GtSpecDb *db, s32 platform_id, const char *dir);
void *specdb_read_parts_info(GtSpecDb *db, u64 code, u32 *out_size);
u32 specdb_can_copy_disable(const char *label, u32 flags_mask);
void *specdb_alloc4_thunk(u32 size);
void *specdb_alloc_align_thunk(u32 align, u32 size);
void specdb_free_thunk(void *ptr);
u32 gtst_v1_valid_magic(GtSpecStrTable *table);
void gtst_v1_ctor(GtSpecStrTable *table);
void gtst_v1_dtor(GtSpecStrTable *table);
void gtst_v1_delete(GtSpecStrTable *table);
u32 gtst_v1_load_path(GtSpecStrTable *table, const char *path);
u32 gtst_v1_load_buffer(GtSpecStrTable *table, const char *path, const u8 *buffer, u32 size);
const char *gtst_v1_string_by_index(GtSpecStrTable *table, u32 index);
u32 gtid_valid_magic(GtSpecIdTable *table);
void gtid_ctor(GtSpecIdTable *table);
void gtid_dtor(GtSpecIdTable *table);
void gtid_delete(GtSpecIdTable *table);
u32 gtid_load_path(GtSpecIdTable *table, const char *path);
u32 gtid_load_buffer(GtSpecIdTable *table, const char *path, const u8 *buffer, u32 size);
const char *gtid_string_by_row_key(GtSpecIdTable *table, u32 row_key);
s32 gtid_compare_key_at(GtSpecIdTable *table, const char *key, u32 index, u32 key_len);
s32 gtid_find_key_index(GtSpecIdTable *table, const char *key);
u32 gtid_row_key_by_string(GtSpecIdTable *table, const char *key);
s32 gtid_compare_key_at_len(GtSpecIdTable *table, const char *key, u32 index);
u32 gtdb_decode_symbol(GtSpecDataTable *table, u32 bits, u8 *out_symbol);
u32 gtdb_decode_symbol_byte(GtSpecDataTable *table, u32 value, u8 *out_symbol);
u32 gtdb_decode_descriptor(GtSpecDataTable *table, const u8 *stream, u8 *out);
void gtdb_ctor(GtSpecDataTable *table);
void gtdb_ctor2(GtSpecDataTable *table);
u32 gtdb_dtor(GtSpecDataTable *table);
u32 gtdb_dtor2(GtSpecDataTable *table);
void gtdb_delete(GtSpecDataTable *table);
s32 gtdb_find_key_index(GtSpecDataTable *table, u32 key);
u32 gtdb_find_key_first(GtSpecDataTable *table, u32 key);
u32 gtdb_count_key(GtSpecDataTable *table, u32 key);
void gtdb_expand_descriptor(GtSpecDataTable *table, const u8 *desc, u8 *out);
void gtdb_decode_row(GtSpecDataTable *table, const u8 *row, u8 *out);
u32 gtdb_read_row_by_index(GtSpecDataTable *table, u32 index, void *out);
void gtdb_init_layout(GtSpecDataTable *table, u8 *buffer);
u32 gtdb_load_buffer(GtSpecDataTable *table, const char *path, u8 *buffer, u32 size);
u32 gtdb_load_path(GtSpecDataTable *table, const char *path);
u32 gtdb_read_row_by_key(GtSpecDataTable *table, u32 key, void *out);
GtSpecFileDesc *gtdb_file_desc_path(GtSpecFileDesc *desc, const char *path);
void specdb_free2_thunk(void *ptr);
void gtst_v2_clear_ptrs(GtSpecTbiTable *table);
void gtst_v2_ctor(GtSpecTbiTable *table);
void gtst_v2_ctor2(GtSpecTbiTable *table);
const u8 *gtst_v2_entry_ptr(GtSpecTbiTable *table, u32 index);
void gtst_v2_release_file(GtSpecTbiTable *table);
void gtst_v2_release_data(GtSpecTbiTable *table);
void gtst_v2_dtor(GtSpecTbiTable *table);
u32 gtst_v2_dtor2(GtSpecTbiTable *table);
u32 gtst_v2_dtor3(GtSpecTbiTable *table);
void *spec_file_load_checked(void *self, const char *path, u8 *buffer, u32 size);
u8 *gtst_v2_alloc_file_buffer(GtSpecTbiTable *table, const char *path);
u32 gtst_v2_load_data_path(GtSpecTbiTable *table, const char *path);
u32 gtst_v2_decode_symbol(GtSpecTbiTable *table, u32 bits, u8 *out_symbol);
u32 gtst_v2_decode_symbol_byte(GtSpecTbiTable *table, u32 value, u8 *out_symbol);
u32 gtst_v2_decode_descriptor(GtSpecTbiTable *table, const u8 *stream, u8 *out);
u32 gtst_v2_load_data_buffer(GtSpecTbiTable *table, const char *path, u8 *buffer, u32 size);
u32 gtst_v2_data_probe(GtSpecTbiTable *table, const char *path);
u8 *gtst_v2_template_ptr(GtSpecTbiTable *table, u32 index);
void gtst_v2_expand_descriptor(GtSpecTbiTable *table, const u8 *desc, u8 *out);
void gtst_v2_decode_row(GtSpecTbiTable *table, const u8 *row, u8 *out);
u32 gtst_v2_entry_offset(GtSpecTbiTable *table, s32 index);
u32 gtst_v2_entry_key(GtSpecTbiTable *table, s32 index);
s32 gtst_v2_find_key_index(GtSpecTbiTable *table, u32 key);
u32 gtst_v2_find_key_first(GtSpecTbiTable *table, u32 key);
u32 gtst_v2_count_key(GtSpecTbiTable *table, u32 key);
void gtst_v2_init_layout(GtSpecTbiTable *table);
void gtst_v2_init_cache(GtSpecTbiTable *table);
u32 gtst_v2_load_buffer(GtSpecTbiTable *table, const char *path, u8 *buffer, u32 size);
u32 gtst_v2_load_path(GtSpecTbiTable *table, const char *path);
u32 gtst_v2_read_row(GtSpecTbiTable *table, u32 index, void *out);
u32 gtst_v2_read_row_by_key(GtSpecTbiTable *table, u32 key, void *out);
void gtst_cache_lock(GtSpecCache *cache);
u32 gtst_cache_unlock(GtSpecCache *cache);
void gtst_cache_ctor(GtSpecCache *cache);
void gtst_cache_dtor(GtSpecCache *cache);
void gtst_cache_delete(GtSpecCache *cache);
u32 gtst_cache_dtor2(GtSpecCache *cache);
u32 gtst_cache_dtor3(GtSpecCache *cache);
u8 *gtst_cache_slot_key(GtSpecCache *cache, s32 slot);
u8 *gtst_cache_slot_age(GtSpecCache *cache, s32 slot);
void gtst_cache_touch(GtSpecCache *cache, s32 slot);
s32 gtst_cache_find(GtSpecCache *cache, u32 key);
s32 gtst_cache_pick(GtSpecCache *cache);
u32 gtst_cache_clear(GtSpecCache *cache);
u32 gtst_cache_init(GtSpecCache *cache, u32 item_size, s32 slot_count);
u8 *gtst_cache_slot_index(GtSpecCache *cache, s32 slot);
u8 *gtst_cache_slot_data(GtSpecCache *cache, s32 slot);
u32 gtst_cache_get_by_key(GtSpecCache *cache, u32 key, void *out);
u32 gtst_cache_put(GtSpecCache *cache, u32 key, u32 index, const void *data);
s32 gtst_cache_find_by_pair(GtSpecCache *cache, u32 key, u32 index);
u32 gtst_cache_get_by_pair(GtSpecCache *cache, u32 key, u32 index, void *out);

/* ---- MSpecDB prototypes (Adhoc natives: ret, argc, argv) --------------- */
void mspecdb_finalize(void);
u64 mspecdb_extract_code_pair(u32 code_lo, u32 code_hi, s32 variant, s32 which);
void mspecdb_load_menu_info(void);
void mspecdb_unload_menu_info(void);
u32 *mspecdb_register_class(u32 *ret);
void mspecdb_initialize(void *ret, s32 argc, void *argv);
void mspecdb_initialize_impl(s32 argc, GT_PTR32(void) *argv, void *out1, void *out2);
const char *mspecdb_helper_377f8(s32 argc, GT_PTR32(void) *argv);
const char *mspecdb_helper_37820(s32 argc, GT_PTR32(void) *argv);
u64 mspecdb_helper_37848(GT_PTR32(void) *argv);
u64 mspecdb_helper_37950(GT_PTR32(void) *argv);
void mspecdb_get_data_version(void *ret, s32 argc, void *argv);
void mspecdb_get_version_dir(void *ret, s32 argc, void *argv);
void mspecdb_get_data_dir(void *ret, s32 argc, void *argv);
void mspecdb_is_exist_id(void *ret, s32 argc, void *argv);
void mspecdb_get_car_label(void *ret, s32 argc, void *argv);
void mspecdb_get_car_label_count(void *ret, s32 argc, void *argv);
void mspecdb_get_car_label_by_index(void *ret, s32 argc, void *argv);
u32 mspecdb_get_car_code_list(void *ret, s32 argc, void *argv);
void mspecdb_get_car_code(void *ret, s32 argc, void *argv);
void mspecdb_get_car_code_by_index(void *ret, s32 argc, void *argv);
void mspecdb_get_car_name(void *ret, s32 argc, void *argv);
void mspecdb_get_car_short_name(void *ret, s32 argc, void *argv);
void mspecdb_get_car_variation(void *ret, s32 argc, void *argv);
void mspecdb_get_car_color_name(void *ret, s32 argc, void *argv);
void mspecdb_get_car_color_rgb(void *ret, s32 argc, void *argv);
void mspecdb_get_car_drivetrain(void *ret, s32 argc, void *argv);
void mspecdb_can_show_catalog_ps(void *ret, s32 argc, void *argv);
void mspecdb_get_car_catalog_ps(void *ret, s32 argc, void *argv);
void mspecdb_get_car_catalog_ps_rpm(void *ret, s32 argc, void *argv);
void mspecdb_get_car_catalog_tq(void *ret, s32 argc, void *argv);
void mspecdb_get_car_catalog_tq_rpm(void *ret, s32 argc, void *argv);
void mspecdb_get_car_catalog_ms(void *ret, s32 argc, void *argv);
void mspecdb_get_car_catalog_length(void *ret, s32 argc, void *argv);
void mspecdb_get_car_catalog_height(void *ret, s32 argc, void *argv);
void mspecdb_get_car_catalog_width(void *ret, s32 argc, void *argv);
void mspecdb_get_car_catalog_displacement(void *ret, s32 argc, void *argv);
void mspecdb_get_car_model_code(void *ret, s32 argc, void *argv);
void mspecdb_get_car_variation_flag(void *ret, s32 argc, void *argv);
void mspecdb_get_car_country(void *ret, s32 argc, void *argv);
void mspecdb_get_car_year(void *ret, s32 argc, void *argv);
void mspecdb_get_car_price(void *ret, s32 argc, void *argv);
void mspecdb_get_car_sell_price(void *ret, s32 argc, void *argv);
void mspecdb_get_car_category(void *ret, s32 argc, void *argv);
void mspecdb_car_code_64(void *ret, s32 argc, void *argv);
void mspecdb_get_index_by_car_label(void *ret, s32 argc, void *argv);
void mspecdb_get_index_by_car_code(void *ret, s32 argc, void *argv);
void mspecdb_get_index_by_course_code(void *ret, s32 argc, void *argv);
void mspecdb_get_maker_code(void *ret, s32 argc, void *argv);
void mspecdb_get_maker_label(void *ret, s32 argc, void *argv);
void mspecdb_get_tuner_code(void *ret, s32 argc, void *argv);
void mspecdb_get_tuner_label(void *ret, s32 argc, void *argv);
void mspecdb_tuner_code_to_label(void *ret, s32 argc, void *argv);
void mspecdb_tuner_label_to_code(void *ret, s32 argc, void *argv);
u32 mspecdb_get_course_label_list(void *ret, s32 argc, void *argv);
void mspecdb_get_course_label(void *ret, s32 argc, void *argv);
u32 mspecdb_get_course_code_list(void *ret, s32 argc, void *argv);
void mspecdb_get_course_code(void *ret, s32 argc, void *argv);
void mspecdb_course_code_64(void *ret, s32 argc, void *argv);
void mspecdb_get_race_code(void *ret, s32 argc, void *argv);
void mspecdb_get_race_label(void *ret, s32 argc, void *argv);
void mspecdb_get_race_spec(void *ret, s32 argc, void *argv);
void mspecdb_create_cars_randomly(void *ret, s32 argc, void *argv);
void mspecdb_get_course_in_raceset(void *ret, s32 argc, void *argv);
void mspecdb_get_number_of_laps_in_raceset(void *ret, s32 argc, void *argv);
void mspecdb_get_prize_in_raceset(void *ret, s32 argc, void *argv);
void mspecdb_get_race_code_from_car(void *ret, s32 argc, void *argv);
void *mspecdb_helper_get_car_label_list(GT_PTR32(void) *out_slot, void *rr_ctx, s32 count);
void mspecdb_get_cars_in_raceset(void *ret, s32 argc, void *argv);
void mspecdb_get_opponent_cars(void *ret, s32 argc, void *argv);
void mspecdb_get_course_max_entry(void *ret, s32 argc, void *argv);
void mspecdb_get_course_condition(void *ret, s32 argc, void *argv);
u32 mspecdb_get_car_label_list(void *ret, s32 argc, void *argv);
void mspecdb_get_car_label_list_by_tuner_label(void *ret, s32 argc, void *argv);
void mspecdb_find_car_code_by_engine_sound_id(void *ret, s32 argc, void *argv);
u32 mspecdb_get_maker_label_list(void *ret, s32 argc, void *argv);
u32 mspecdb_get_maker_label_list_pair(void *ret, s32 argc, void *argv);
void mspecdb_get_maker_size(void *ret, s32 argc, void *argv);
void mspecdb_get_tuner_id(void *ret, s32 argc, void *argv);
u32 mspecdb_get_tuner_label_list(void *ret, s32 argc, void *argv);
u32 mspecdb_get_tuner_label_list_pair(void *ret, s32 argc, void *argv);
void mspecdb_get_tuner_index(void *ret, s32 argc, void *argv);
void mspecdb_get_tuner_size(void *ret, s32 argc, void *argv);
void mspecdb_get_code_hash(void *ret, s32 argc, void *argv);
void mspecdb_check_generic_flag(void *ret, s32 argc, void *argv);
void mspecdb_get_course_layout_count(void *ret, s32 argc, void *argv);
void mspecdb_extract_table_number(void *ret, s32 argc, void *argv);
void mspecdb_extract_id(void *ret, s32 argc, void *argv);
void mspecdb_get_tuner_car_label_count(void *ret, s32 argc, void *argv);
void mspecdb_can_run(void *ret, s32 argc, void *argv);
void mspecdb_is_dirt(void *ret, s32 argc, void *argv);
void mspecdb_get_maker_car_code_list(void *ret, s32 argc, void *argv);
void mspecdb_get_tuner_car_code_list(void *ret, s32 argc, void *argv);
void mspecdb_get_tuner_car_label_list(void *ret, s32 argc, void *argv);

/* ---- external helpers used by this subsystem --------------------------- */
#define spec_operator_delete   FUN_00360654
#define specdb_code_split_hi   FUN_0012c4c0
#define specdb_code_split_lo   FUN_0012c4c8
#define gt_strlen              FUN_00331f60
#define gt_strcmp              FUN_00331fd8
#define gt_memset              FUN_00332018
#define gt_memcmp              FUN_00332170
#define gt_memcpy              FUN_00375a88
#define gt_strcpy              FUN_00377b6c
#define gt_strcat              FUN_003779ac
#define gt_strncpy             FUN_00378830
#define gt_snprintf            FUN_0033367c
#define gt_alloc_aligned       FUN_00331840
#define gt_alloc4              FUN_00331da0
#define gt_malloc              FUN_0035e344
#define gt_free                FUN_00331254
#define gt_file_desc_init      FUN_00308e58
#define gt_file_desc_stat      FUN_0030ac60
#define gt_file_desc_load      FUN_0030c204
#define gt_file_desc_load_range FUN_0030c170
#define gt_file_reader_ctor    FUN_00308c04
#define gt_file_reader_open    FUN_0030899c
#define gt_file_reader_seek    FUN_003085c0
#define gt_file_reader_read    FUN_00308650
#define gt_file_reader_close   FUN_00308778
#define gt_file_reader_dtor    FUN_00308808
#define gt_lwmutex_init        FUN_003304b0
#define gt_lwmutex_lock        FUN_003304e0
#define gt_lwmutex_unlock      FUN_0033057c
#define gt_lwmutex_destroy     FUN_00324dc4

void spec_operator_delete(void *p);
u32 specdb_code_split_hi(u32 lo, u32 hi);
u32 specdb_code_split_lo(u32 lo, u32 hi);
u32 gt_strlen(const char *s);
s32 gt_strcmp(const char *a, const char *b);
void *gt_memset(void *dst, s32 value, u32 len);
s32 gt_memcmp(const void *a, const void *b, u32 len);
void *gt_memcpy(void *dst, const void *src, u32 len);
void *gt_strcpy(char *dst, const char *src);
char *gt_strcat(char *dst, const char *src);
char *gt_strncpy(char *dst, const char *src, u32 len);
s32 gt_snprintf(char *dst, u32 size, const char *fmt, ...);
void *gt_alloc_aligned(u32 align, u32 size);
void *gt_alloc4(u32 size);
void *gt_malloc(u32 size);
void gt_free(void *p);
void gt_file_desc_init(GtSpecFileDesc *desc);
void gt_file_desc_stat(GtSpecFileDesc *desc, const char *path);
void gt_file_desc_load(GtSpecFileDesc *desc, const char *path, u8 flag);
void gt_file_desc_load_range(GtSpecFileDesc *desc, const char *path, u8 *buffer, u32 size, u8 flag);
void gt_file_reader_ctor(void *reader);
s32 gt_file_reader_open(void *reader, const char *path, u32 a2, u32 a3);
u64 gt_file_reader_seek(void *reader, u32 a1, u32 a2, u32 a3);
s32 gt_file_reader_read(void *reader, void *out);
s32 gt_file_reader_close(void *reader);
void gt_file_reader_dtor(void *reader);
void gt_lwmutex_init(void *mutex);
void gt_lwmutex_lock(void *mutex);
u32 gt_lwmutex_unlock(void *mutex);
u32 gt_lwmutex_destroy(void *mutex);

/* ---- Adhoc VM / HObject helpers used by the MSpecDB natives ----------- */
#define spec_vm_assert               FUN_00257b7c
#define spec_vm_alloc                FUN_00257c20
#define spec_vm_assign_ref           FUN_00257ad8
#define spec_vm_assign_slot          FUN_00257ab8
#define spec_vm_release_ref          FUN_002579ec
#define spec_vm_string_object        FUN_002692d4
#define spec_vm_int_object           FUN_00281b1c
#define spec_vm_hstring_from_cstr    FUN_00381eb8
#define spec_vm_hstring_assign       FUN_003815e0
#define spec_vm_hstring_release      FUN_0038142c
#define spec_vm_refcount_add         FUN_0035c804
#define spec_vm_type_id              FUN_00267f34
#define spec_vm_is_type              FUN_00272f20
#define spec_vm_hobject_type_a       FUN_00267f34
#define spec_vm_register_module      FUN_00389810
#define spec_vm_register_method      FUN_00382fb0
#define spec_vm_global_name          FUN_00265b3c
#define spec_vm_global_name_release  FUN_00265d68
#define spec_vm_class_init           FUN_0027a914
#define spec_vm_string_ctor          FUN_00381e00
#define spec_vm_get_static_null      FUN_0027ea5c
#define spec_vm_get_static_a         FUN_0025970c

#define specdb_vm_static_string_00570fd0 DAT_00570fd0
extern const u8 DAT_00570fd0[];
extern const char s_HObject_00497d48[];
extern const char s_d_0049846c[];
extern const char s_d_kg_0049847c[];
extern const char s_dashes_0049845c[];
extern const char s_minus_00498460[];
extern const char s_d_s_00498464[];
extern const char s_s_s_00498470[];
extern const char s_s_00498478[];
extern const char s_d_mm_00498484[];
extern const char s_cc_0049848c[];
extern const char s_no_such_car_color_00498434[];
extern const char s_tuner_s_0049849c[];
extern const char s_tuner_004984a8[];
extern const char s_basic_string_substr_004984b0[];
extern const char s_maker_s_00498490[];
extern const char s_crs_s_cinf_004984ec[];
extern const char s_dirt_disable_004984f8[];
extern const char s_MRaceSpec_004984c8[];
extern const char s_japanese_0049df44[];
extern const char s_american_0049df38[];
extern const char s_PartsInfo_tbi_0049e1ec[];
extern const char s_PartsInfo_tbd_0049e220[];
extern const char s_RaceInfo_tbi_0049e1fc[];
extern const char s_RaceInfo_tbd_0049e1b8[];
extern const char s_UnistrDB_sdb_0049e20c[];
extern GT_PTR32(const char) const specdb_car_drivetrain_names_0048432c[5];
extern const char s_GT_PSP_JP2817_0049e1a8[];
extern const char s_dbt_0049e1c8[];
extern const char s_idi_0049e1d0[];
extern const char s_StrDB_sdb_0049e1d8[];
extern const char s_slash_0049e21c[];
extern const u8 specdb_id_tables_004d9ef0[];

typedef u64 (*GtFn_GtSpecVfn_to_u64)(void *);
typedef u32 (*GtFn_GtSpecVfn_to_u32)(void *);
typedef s32 (*GtFn_GtSpecVfn_to_s32)(void *);
typedef void (*GtFn_GtSpecVfn_v2)(void *, void *);
typedef void (*GtFn_GtSpecVfn_v3)(void *, void *, u32);
typedef union GtSpecVfn {
    GT_PTR32(void) p;
    GT_FNPTR32(GtFn_GtSpecVfn_to_u64) to_u64;
    GT_FNPTR32(GtFn_GtSpecVfn_to_u32) to_u32;
    GT_FNPTR32(GtFn_GtSpecVfn_to_s32) to_s32;
    GT_FNPTR32(GtFn_GtSpecVfn_v2) v2;
    GT_FNPTR32(GtFn_GtSpecVfn_v3) v3;
} GtSpecVfn;

static __inline__ void *spec_ptr_read(const u8 *p)
{
    union {
        GT_PTR32(void) ptr;
        u8 bytes[sizeof(GT_PTR32(void))];
    } u;
    u32 i;
    for (i = 0; i < sizeof(GT_PTR32(void)); i++)
        u.bytes[i] = p[i];
    return GT_LOAD_P(void, u.ptr);
}

static __inline__ void spec_ptr_write(u8 *p, void *ptr)
{
    union {
        GT_PTR32(void) ptr;
        u8 bytes[sizeof(GT_PTR32(void))];
    } u;
    u32 i;
    GT_STORE_P(u.ptr , ptr);
    for (i = 0; i < sizeof(GT_PTR32(void)); i++)
        p[i] = u.bytes[i];
}

static __inline__ GtSpecVfn spec_vfn(void *obj, u32 byte_offset)
{
    union {
        GtSpecVfn fn;
        u8 bytes[sizeof(GT_PTR32(void))];
    } u;
    const u8 *vt = (const u8 *)spec_ptr_read((const u8 *)obj);
    const u8 *p = vt + byte_offset;
    u32 i;
    for (i = 0; i < sizeof(GT_PTR32(void)); i++)
        u.bytes[i] = p[i];
    return u.fn;
}

#define SPEC_HV_GET_STRING(out, obj) (GT_LOAD_FN(GtFn_GtSpecVfn_v2, spec_vfn((obj), 0x0c).v2)((out), (obj)))
#define SPEC_HV_TO_INT(obj)          (GT_LOAD_FN(GtFn_GtSpecVfn_to_s32, spec_vfn((obj), 0x3c).to_s32)((obj)))
#define SPEC_HV_TO_INDEX(obj)        (GT_LOAD_FN(GtFn_GtSpecVfn_to_u32, spec_vfn((obj), 0x4c).to_u32)((obj)))
#define SPEC_HV_TO_U64(obj)          (GT_LOAD_FN(GtFn_GtSpecVfn_to_u64, spec_vfn((obj), 0x50).to_u64)((obj)))
#define SPEC_HV_ARRAY_COUNT(obj)     (GT_LOAD_FN(GtFn_GtSpecVfn_to_u32, spec_vfn((obj), 0x7c).to_u32)((obj)))
#define SPEC_HV_ARRAY_GET(out,obj,i) (GT_LOAD_FN(GtFn_GtSpecVfn_v3, spec_vfn((obj), 0x84).v3)((out), (obj), (i)))
#define SPEC_HV_FIELD_40(obj)        (GT_LOAD_FN(GtFn_GtSpecVfn_to_u32, spec_vfn((obj), 0x40).to_u32)((obj)))

#define SPEC_VM_RELEASE_HSTRING(hptr, marker) do { \
    const u8 *spec_hp = (const u8 *)(hptr); \
    if (spec_hp - 0x0c != (const u8 *)DAT_00570fd0 && \
        spec_vm_refcount_add((void *)(spec_hp - 4), -1) < 1) \
        spec_vm_hstring_release((void *)(spec_hp - 0x0c), (marker)); \
} while (0)

void spec_vm_assert(const char *msg);
void *spec_vm_alloc(u32 size, u32 align);
void spec_vm_assign_ref(void *ref_holder, void *value);
void spec_vm_assign_slot(void *dst_slot, void *src_slot);
u32 spec_vm_release_ref(void *ref_holder);
void FUN_00259ee8(void *holder, u32 unused, u32 low, u32 high);
/* o32 aligns a 64-bit argument to a register pair; the definition takes the skipped register and both halves. */
static __inline__ __attribute__((unused)) void spec_vm_int64_object(void *holder, u64 value)
{
    FUN_00259ee8(holder, 0, (u32) value, (u32) (value >> 32));
}
void spec_vm_string_object(void *holder, void *hstring_ptr_slot);
void spec_vm_int_object(void *holder, u32 value);
void spec_vm_hstring_from_cstr(void *out, const char *s, void *marker);
void spec_vm_hstring_assign(GT_PTR32(void) *dst, GT_PTR32(void) *src);
void spec_vm_hstring_release(void *hstring_base, void *marker);
s32 spec_vm_refcount_add(void *refcnt, s32 delta);
u32 spec_vm_type_id(void);
u32 spec_vm_is_type(void *obj, u32 type_id);
void spec_vm_register_module(void *module, const char *name, void *constant_slot);
void spec_vm_register_method(void *module, const char *name, void *fn);
void spec_vm_global_name(void *out, const char *name);
void spec_vm_global_name_release(void *name_holder);
void spec_vm_class_init(void *obj, void *name_holder);

/* MSpecDB core helpers (0x12xxxx / 0x13xxxx) called by the natives */
#define specdb_core_menu_load_a           FUN_0012c864
#define specdb_core_menu_load_b           FUN_0012c844
#define specdb_core_menu_unload_a         FUN_0012c908
#define specdb_core_menu_unload_b         FUN_0012c910
#define specdb_core_initialize            FUN_0012ae54
#define specdb_core_path                  FUN_0012d1cc
#define specdb_core_count_table0          FUN_0012d090
#define specdb_core_count_table34         FUN_0012d098
#define specdb_core_exists_code           FUN_0012bfa0
#define specdb_core_code_to_name          FUN_0012bfe0
#define specdb_core_format_by_index       FUN_0012d19c
#define specdb_core_code_strdb_name       FUN_0012d1ec
#define specdb_core_code_strdb_short      FUN_0012ca9c
#define specdb_core_parse_code64          FUN_0012cebc
#define specdb_core_parse_hstring         FUN_0012ce68
#define specdb_core_code_from_string      FUN_0012c170
#define specdb_core_racecode_from_string  FUN_0012d014
#define specdb_core_unpack_code           FUN_0012c338
extern u8 specdb_menu_loaded_004dec20;

void specdb_core_menu_load_a(void);
void specdb_core_menu_load_b(void);
void specdb_core_menu_unload_a(void);
void specdb_core_menu_unload_b(void);
void specdb_core_initialize(void *path);
char *specdb_core_path(void);
u32 specdb_core_count_table0(void);
u32 specdb_core_count_table34(void);
u32 specdb_core_exists_code(u32 lo, u32 hi);
u32 specdb_core_code_to_name(u32 lo, u32 hi, char *buf, u32 cap);
s32 specdb_core_format_by_index(u32 index, char *buf, u32 cap);
void specdb_core_code_strdb_name(u32 lo, u32 hi, char *buf, u32 cap);
void specdb_core_code_strdb_short(u32 lo, u32 hi, char *buf, u32 cap);
u32 specdb_core_parse_code64(u32 lo, u32 hi, void *out1, void *out2);
u32 specdb_core_parse_hstring(void *hstring, void *out1, void *out2);
u64 specdb_core_code_from_string(const char *str);
u64 specdb_core_racecode_from_string(const char *str);
u32 specdb_core_unpack_code(u32 lo, u32 hi, u32 *out);

/* Fill the 256-byte "no such car" label buffer the car-label natives use. */
static __inline__ void specdb_fill_car_label_buffer(char *buf)
{
    /* Copy the 12-byte "no such car" constant locally (no static data). */
    buf[0] = 'n'; buf[1] = 'o'; buf[2] = ' '; buf[3] = 's';
    buf[4] = 'u'; buf[5] = 'c'; buf[6] = 'h'; buf[7] = ' ';
    buf[8] = 'c'; buf[9] = 'a'; buf[10] = 'r'; buf[11] = '\0';
    gt_memset(buf + 12, 0, 0xf4);
}

/* ---- external SpecDB/car/race readers called by the MSpecDB natives ---- */
#define spec_car_spec_ctor           FUN_0012e2cc
#define spec_car_spec_dtor           FUN_0012e448
#define spec_car_spec_bind_code      FUN_00131b10
#define spec_car_spec_bind_label     FUN_00131b88
#define spec_car_spec_label_value    FUN_00131c2c
#define spec_car_spec_find_flag      FUN_00131ec4
#define spec_car_spec_get_code       FUN_00132184
#define spec_car_spec_get_name_a     FUN_00132268
#define spec_car_spec_get_name_b     FUN_0013228c
#define spec_car_spec_get_name_c     FUN_001322d8
#define spec_car_spec_get_name_d     FUN_00132324
#define spec_car_spec_get_prop        FUN_00131f64
#define spec_car_spec_has_variation   FUN_0012e944
#define spec_car_spec_variation       FUN_0012e890
#define spec_car_spec_ps              FUN_0012e988
#define spec_car_spec_tq              FUN_0012e9e0
#define spec_car_spec_length          FUN_0012ea38
#define spec_car_spec_height          FUN_0012ea74
#define spec_car_spec_width           FUN_0012eab0
#define spec_car_spec_ms              FUN_0012eaec
#define spec_car_spec_count           FUN_0012e73c
#define spec_car_spec_select_index    FUN_0012e748
#define spec_car_spec_setup_code      FUN_0012c4d0
#define specdb_course_label_format    FUN_0012d1b4
#define spec_race_ctx_ctor            FUN_0012db74
#define spec_race_ctx_dtor            FUN_0012dc38
#define spec_race_ctx_load_label      FUN_0012de54
#define spec_race_ctx_load_code       FUN_0012dd70
#define spec_race_ctx_value           FUN_0012d970
#define spec_race_ctx_laps            FUN_0012d790
#define spec_race_ctx_prize           FUN_0012d990
#define spec_race_ctx_entry_count     FUN_0012d784
#define spec_race_ctx_name_from_code  FUN_0012d2dc
#define specdb_flag_from_code         FUN_0012c67c
#define specdb_field_from_code        FUN_0012c69c
#define specdb_country_from_code      FUN_0012ce48
#define specdb_year_from_code         FUN_0012ce28
#define specdb_price_from_code        FUN_0012ce08
#define specdb_sell_from_code         FUN_0012cdd8
#define specdb_category_from_code     FUN_0012cd98
#define specdb_course_code_from_cstr  FUN_0012c204
#define specdb_course_code_pack       FUN_0012c0b0
#define specdb_code_identity          FUN_0012c0c0
#define specdb_race_code_lookup       FUN_0012c308
#define spec_rgba_from_color          FUN_001601dc
#define spec_vec_object                FUN_002002f4
#define specdb_mracespec_object       FUN_000362f4
#define specdb_mracespec_validate     FUN_00034e68
#define gt_strstr                     FUN_00378a4c
#define specdb_car_label_lookup       FUN_0012c1b8
#define specdb_tuner_id_from_label    FUN_001288a4
#define specdb_tuner_index_from_label FUN_001288dc
#define specdb_maker_name_from_id     FUN_00128880
#define specdb_tuner_name_from_id     FUN_001288b8
#define specdb_maker_table            FUN_00128890
#define specdb_tuner_table            FUN_001288c8
#define specdb_country_name_from_id   FUN_00128964
#define specdb_disable_flag_from_code FUN_00128810
#define specdb_format_int_2ba514      FUN_002ba514
#define specdb_hstring_compare        FUN_00389750
#define specdb_hstring_substr         FUN_0038996c
#define specdb_hstring_concat         FUN_00385124
#define specdb_crc32                  FUN_00325e88
#define specdb_panic                  FUN_00356edc
#define specdb_alloc_36061c           FUN_0036061c
#define specdb_free_35dfc0            FUN_0035dfc0
#define specdb_select_pairs           FUN_0012d56c
#define specdb_make_object_48c18      FUN_00048c18
#define specdb_cinf_parse             FUN_000f9df8
#define specdb_cinf_read              FUN_000f9a54
#define spec_vm_bool_object           FUN_00293a6c
#define spec_vm_int_obj2              FUN_0025ba8c
#define spec_vm_array_empty           FUN_00294a70
#define spec_vm_array_create          FUN_00294c1c
#define spec_vm_assign_slot_a         FUN_00257a78
#define spec_vector_take_aux          FUN_0038603c
#define spec_vector_fill_insert       FUN_00381f30
#define spec_vector_erase_range       FUN_00381798
#define spec_vm_default_object        FUN_00272aa0
#define spec_vm_static_type_a         FUN_0025970c
#define spec_vm_static_type_b         FUN_0027ea5c
#define spec_format_unit              FUN_00344c30
#define spec_format_unit_b            FUN_00344cfc
#define spec_format_unit_c            FUN_00344cb8
#define gt_sprintf                    FUN_00333640

extern const u8 DAT_0056550c[];
#define specdb_unit_table_0056550c DAT_0056550c

void spec_car_spec_ctor(void *ctx);
void spec_car_spec_dtor(void *ctx);
void spec_car_spec_bind_code(void *ctx, u32, u32, u32);
void spec_car_spec_bind_label(void *ctx, const char *label);
u32 spec_car_spec_label_value(void *ctx);
s32 spec_car_spec_find_flag(void *ctx, u32 mask);
const char *spec_car_spec_get_code(void *ctx);
const char *spec_car_spec_get_name_a(void *ctx);
const char *spec_car_spec_get_name_b(void *ctx);
const char *spec_car_spec_get_name_c(void *ctx);
const char *spec_car_spec_get_name_d(void *ctx);
u32 spec_car_spec_get_prop(void *ctx);
u32 spec_car_spec_has_variation(void *ctx);
u32 spec_car_spec_variation(void *ctx);
u32 spec_car_spec_ps(void *ctx);
u32 spec_car_spec_tq(void *ctx);
u32 spec_car_spec_length(void *ctx);
u32 spec_car_spec_height(void *ctx);
u32 spec_car_spec_width(void *ctx);
u32 spec_car_spec_ms(void *ctx);
u32 spec_car_spec_count(void *ctx);
u32 spec_car_spec_select_index(void *ctx, u32 index);
u32 spec_car_spec_setup_code(void *ctx, u64 *out64, u32 *out32, s32 count, u32 seed);
s32 specdb_course_label_format(u32 index, char *buf, u32 size);
void spec_race_ctx_ctor(void *ctx);
void spec_race_ctx_dtor(void *ctx);
u32 spec_race_ctx_load_label(void *ctx, const char *label);
u32 spec_race_ctx_load_code(void *ctx, u32, s32, s32);
u64 spec_race_ctx_value(void *ctx);
u32 spec_race_ctx_laps(void *ctx);
u32 spec_race_ctx_prize(void *ctx, u32 index);
u32 spec_race_ctx_entry_count(void *ctx);
const char *spec_race_ctx_name_from_code(u32, u32);
u32 specdb_flag_from_code(u32, u32);
u32 specdb_field_from_code(u32, u32);
u32 specdb_country_from_code(u32, u32);
s32 specdb_year_from_code(u32, u32);
u32 specdb_price_from_code(u32, u32);
u32 specdb_sell_from_code(u32, u32);
u32 specdb_category_from_code(u32, u32);
u32 specdb_course_code_from_cstr(u32 lo, u32 hi);
u64 specdb_course_code_pack(u32 value);
u64 specdb_code_identity(u32 value);
void spec_rgba_from_color(u32 *rgba, u32 color);
void spec_vec_object(void *out_slot, const u32 *vec);
void specdb_mracespec_object(void *out_slot);
u64 specdb_mracespec_validate(void *obj, u32 unused, u32 code_lo, u32 code_hi);
const char *gt_strstr(const char *haystack, const char *needle);
u32 specdb_car_label_lookup(const char *label);
u64 specdb_race_code_lookup(const char *label);
u32 specdb_tuner_id_from_label(const char *label);
s32 specdb_tuner_index_from_label(const char *label);
const char *specdb_maker_name_from_id(u32 id);
const char *specdb_tuner_name_from_id(u32 id);
const void *specdb_maker_table(u32 *count_out);
const void *specdb_tuner_table(u32 *count_out);
const char *specdb_country_name_from_id(u32 id);
u32 specdb_disable_flag_from_code(const char *label, u64 code);
void specdb_format_int_2ba514(u32 value, u32 a2, u32 a3, char *buf, u32 cap);
s32 specdb_hstring_compare(void *slot, const char *prefix, u32 pos, u32 len);
void specdb_hstring_substr(void *out_slot, void *src_slot, u32 pos, s32 count);
void specdb_hstring_concat(void *out_slot, void *a_slot, void *b_slot);
u32 specdb_crc32(u32 seed, const void *buf, u32 len);
void specdb_panic(const char *msg);
void *specdb_alloc_36061c(u32 size);
void specdb_free_35dfc0(void *ptr);
u32 specdb_select_pairs(void *pairs, u32 accepted, void *out64, u32 *out32, u32 count, u32 seed);
void specdb_make_object_48c18(void *out_slot, u32, u32, u32, u32 index);
void specdb_cinf_parse(void *handle);
u32 specdb_cinf_read(void *handle);
void spec_vm_bool_object(void *out_slot, u32 value);
void spec_vm_int_obj2(void *out_slot, u32 value);
void spec_vm_array_empty(void *out_slot);
void spec_vm_array_create(void *out_slot, u32 count);
void spec_vm_assign_slot_a(void *dst_slot, void *src_slot);
void spec_vector_take_aux(void *vec, void *end, void *elem_slot);
void spec_vector_fill_insert(void *vec, void *end, u32 count, void *value_slot);
void spec_vector_erase_range(void *vec, void *new_end, void *old_end);
void spec_vm_default_object(void *out_slot);
u32 spec_vm_static_type_a(void);
u32 spec_vm_static_type_b(void);
const char *spec_format_unit(void *table);
const char *spec_format_unit_b(void *table);
const char *spec_format_unit_c(void *table);
void gt_sprintf(char *dst, const char *fmt, ...);

static __inline__ void specdb_ret_int(void *ret, u32 value)
{
    void *tmp GT_SLOT_INIT;
    spec_vm_int_object(&tmp, value);
    spec_vm_assign_ref(ret, tmp);
    spec_vm_release_ref(&tmp);
}

static __inline__ void specdb_ret_bool(void *ret, u32 value)
{
    void *tmp GT_SLOT_INIT;
    spec_vm_bool_object(&tmp, value);
    spec_vm_assign_ref(ret, tmp);
    spec_vm_release_ref(&tmp);
}

static __inline__ void specdb_ret_int2(void *ret, u32 value)
{
    void *tmp GT_SLOT_INIT;
    spec_vm_int_obj2(&tmp, value);
    spec_vm_assign_ref(ret, tmp);
    spec_vm_release_ref(&tmp);
}

static __inline__ void specdb_ret_u64(void *ret, u64 value)
{
    void *tmp GT_SLOT_INIT;
    spec_vm_int64_object(&tmp, value);
    spec_vm_assign_ref(ret, tmp);
    spec_vm_release_ref(&tmp);
}

static __inline__ void specdb_ret_hstring_slot(void *ret, void *hstring_slot)
{
    void *strobj GT_SLOT_INIT;
    spec_vm_string_object(&strobj, hstring_slot);
    spec_vm_assign_ref(ret, strobj);
    spec_vm_release_ref(&strobj);
}

static __inline__ void specdb_ret_string(void *ret, const char *text)
{
    void *hstr GT_SLOT_INIT;
    void *strobj GT_SLOT_INIT;
    u8 marker[4];
    spec_vm_hstring_from_cstr(&hstr, text, marker);
    spec_vm_string_object(&strobj, &hstr);
    spec_vm_assign_ref(ret, strobj);
    spec_vm_release_ref(&strobj);
    SPEC_VM_RELEASE_HSTRING(hstr, marker);
}

/* Append a value slot to an HArray std::vector at object offset 0x14. */
static __inline__ void specdb_array_push(void *array, void *elem_slot)
{
    u8 *base = (u8 *)array;
    void *end = spec_ptr_read(base + 0x18);
    void *cap = spec_ptr_read(base + 0x1c);
    if (end == cap) {
        spec_vector_take_aux(base + 0x14, end, elem_slot);
    } else {
        if (end)
            spec_vm_assign_slot_a(end, elem_slot);
        end = spec_ptr_read(base + 0x18);
        spec_ptr_write(base + 0x18, (u8 *)end + sizeof(GT_PTR32(void)));
    }
}

#endif /* GT_SPECDB_H */
