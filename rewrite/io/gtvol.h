/*
 * Gran Turismo PSP (EU UCES01245 v2.00) - GT.VOL file system, readable rewrite.
 *
 * The game's volume reader is one C++ class.  The static initialiser at 0x00000E4C builds
 * its single instance at 0x004DD9E8 and mounts "disc0:/PSP_GAME/USRDIR/GT.VOL" as "/"
 * (beside "/prx" = disc0:/PSP_GAME/USRDIR/MODULE and "/ms0" = ms0:).  Primary vtable
 * address point 0x004D3D60 (slot offsets in the comments below); a second base (the
 * worker object, outside this subsystem) sits at +0xA0 with vtable 0x004D3E40.
 *
 * It also owns the "game install" feature: GT.VOL file data can be copied to
 * ms0:/PSP/SAVEDATA/<GameProductNumberShort><SaveDataUserIdForGameInstall>/CONTENTS.DAT
 * and is then read from the Memory Stick, chunk by chunk, after a per-64KiB CRC check
 * against the hash table stored in GT.VOL blocks 1..ToCBlockOffset.
 *
 * Readable names map to the image symbol of the same address (the ReLean registry
 * name) through the #defines below, so one text is both the port source and the
 * translation unit ReLean checks against the original bytes.
 */
#ifndef GT_VOL_H
#define GT_VOL_H

#include "../include/gt_types.h"

#define GT_VOL_MAGIC         0x71D319F3u /* header word 0 (plain) */
#define GT_VOL_MAGIC_PACKED  0x515111D3u /* variant: whole ToC in memory, compressed pages; not on the EU disc */
#define GT_VOL_BLOCK         0x800u      /* header, hash and ToC block size */
#define GT_VOL_CHUNK_SHIFT   16          /* file data is tracked/installed in 64 KiB chunks */
#define GT_VOL_MAX_PAGES     64          /* ToC page cache slots */
#define GT_VOL_PAGE_POOL     0xC000u     /* ToC page cache arena */
#define GT_VOL_MAX_OPEN      32          /* open-file states (0x280-byte pool of 0x14-byte items) */

/* GtVolStat.kind / error codes the class stores in node and request objects */
#define GT_FS_OK         0
#define GT_FS_ENOSYS     2  /* also the base class's "node has no volume entry" */
#define GT_FS_ENOENT     9
#define GT_FS_EISDIR     10
#define GT_FS_EBADF      0x15
#define GT_FS_EINVAL     0xF

#define GT_SCE_ERR_80A00032 0x80A00032u /* savedata-utility result the installer reports as 3 */
#define PSP_O_RDONLY 0x0001
#define PSP_O_RDWR   0x0003
#define PSP_O_NOWAIT 0x8000 /* 0x4001 = RDONLY | 0x4000 (the installer's open) */
#define PSP_SEEK_SET 0

/* GtVolStat.type */
#define GT_VOL_FILE        1
#define GT_VOL_FILE_PACKED 2 /* stored with the C5 EE F7 FF + raw-DEFLATE wrapper; the reader returns stored bytes */
#define GT_VOL_DIR         3

/* ------------------------------------------------------------------------------ */
/* Image data                                                                     */
/* ------------------------------------------------------------------------------ */

/* 256-byte S-box: ToC bytes decode as sbox[b]; file data is XORed with sbox[pos & 0xFF]. */
extern u8 gtvol_sbox_0048ebc0[];
/* CRC-32 tables (4 polynomials) used for the per-chunk install hashes. */
extern GT_PTR32(u32) gtvol_chunk_crc_tab0_004b216c;
extern GT_PTR32(u32) gtvol_chunk_crc_tab1_004b2170;
extern GT_PTR32(u32) gtvol_chunk_crc_tab2_004b2174;
extern GT_PTR32(u32) gtvol_chunk_crc_tab3_004b2178;
/* CRC-32 table of the CONTENTS.CNF install record. */
extern u32 gtvol_record_crc_004d3ec8[];
/* vtables (address points) */

/* ------------------------------------------------------------------------------ */
/* Objects                                                                        */
/* ------------------------------------------------------------------------------ */

/* Light-weight mutex wrapper (0x3304B0 init, 0x3304D8 destroy, 0x3304E0 lock, 0x33057C unlock). */
typedef struct GtMutex {
    u32 opaque[10];
} GtMutex;

/* Movable-block arena (handle allocator, 0x327xxx); begins with its own GtMutex. */
typedef struct GtPool {
    u32 opaque[20];
} GtPool;

/* Opaque objects of other subsystems, referenced by pointer only. */
typedef struct GtString GtString;       /* ref-counted string (0x313Axx) */
typedef struct GtPoolBlock GtPoolBlock; /* movable arena block; lock it to get its address */

/* {pointer, size} block handed to gt_pool_setup. */
typedef struct GtPoolArena {
    GT_PTR32(void) base;
    u32 size;
} GtPoolArena;

/* Fixed-capacity string builder used on the stack: assign/append keep buf NUL-terminated. */
typedef struct GtPathBuf {
    GT_PTR32(char) buf;
    u32 cap;
    u32 len;
} GtPathBuf;

/* One ToC page-cache slot. */
typedef struct GtVolPageSlot {
    GT_PTR32(GtPoolBlock) handle; /* arena block holding the raw (still S-boxed) page bytes */
    u16 page;   /* page index */
    u8 units;   /* page length / 0x40, truncated to 8 bits: only used for ordering */
    u8 depth;   /* lookup depth that loaded it (index pages +1, folder pages +4) */
} GtVolPageSlot;

/* Result of a path lookup (0x3C bytes, stored in a node at +0xA8). */
typedef struct GtVolStat {
    u32 kind;        /* +0x00: GT_FS_OK, else an error code */
    u32 type;        /* +0x04: GT_VOL_FILE / GT_VOL_FILE_PACKED / GT_VOL_DIR */
    u32 packed;      /* +0x08: 1 when stored compressed (only written for packed files) */
    u32 field_0c;
    u32 size_lo;     /* +0x10: file size seen by the game (uncompressed) */
    u32 size_hi;
    u32 stored_lo;   /* +0x18: bytes on disc = bytes the reader returns */
    u32 stored_hi;
    u32 field_20[7];
} GtVolStat;

/* GtVolStat plus the entry's data offset (filled by volume_find, returned by value). */
typedef struct GtVolFileInfo {
    GtVolStat stat;
    u32 offset_units; /* +0x3C: data offset / 0x40, relative to the data area */
} GtVolFileInfo;

/* File-system node (base-class object; only the fields this class touches). */
typedef struct GtFsNode {
    u32 field_00[14];
    GT_PTR32(void) fs;          /* +0x38 */
    u32 field_3c[5];
    GT_PTR32(GtString) path;    /* +0x50: path relative to the mount point */
    u32 field_54[10];
    u32 special;       /* +0x7C: nonzero -> not backed by a volume entry */
    u32 field_80[10];
    GtVolStat stat;    /* +0xA8 */
    u32 field_e4[4];
    u32 offset_units;  /* +0xF4 */
} GtFsNode;

/* Per-open-file read state (0x14 bytes, from the global handle pool). */
typedef struct GtVolOpenFile {
    s32 fd;        /* +0x00: sceIo fd on GT.VOL or on CONTENTS.DAT */
    u32 base;      /* +0x04: file start; absolute in GT.VOL, or relative to data_offset in CONTENTS.DAT */
    u32 pos;       /* +0x08 */
    u32 remaining; /* +0x0C */
    s32 source;    /* +0x10: <0 GT.VOL, >0 install generation the fd was opened under */
} GtVolOpenFile;

/* Open request / file handle (base-class object). */
typedef struct GtFsRequest {
    u32 field_00;
    u32 error;            /* +0x04 */
    GT_PTR32(GtFsNode) node;       /* +0x08 */
    u32 not_seekable;     /* +0x0C */
    GT_PTR32(GtVolOpenFile) file;  /* +0x10 */
} GtFsRequest;

/* Read request: destination and length. */
typedef struct GtIoBuffer {
    GT_PTR32(u8) data;
    u32 len;
} GtIoBuffer;

/* Install record (0x40 bytes, CONTENTS.CNF): CONTENTS.DAT stat + volume serial + CRC. */
typedef struct GtVolInstallRecord {
    u32 ctime[4];  /* +0x00: CONTENTS.DAT st_ctime */
    u32 mtime[4];  /* +0x10: st_mtime */
    u32 size_lo;   /* +0x20: st_size */
    u32 size_hi;
    u32 serial_lo; /* +0x28: volume serial (header +0x08) */
    u32 serial_hi;
    u32 zero[3];
    u32 crc;       /* +0x3C: CRC-32 of bytes 0..0x3B, stored big-endian */
} GtVolInstallRecord;

/* SceIoStat (0x58 bytes). */
typedef struct GtIoStat {
    u32 mode;
    u32 attr;
    u32 size_lo;
    u32 size_hi;
    u32 ctime[4];
    u32 atime[4];
    u32 mtime[4];
    u32 private_data[6]; /* [0] = start sector for UMD files */
} GtIoStat;

/* SceIoDirent (0x160 bytes: stat, name[256], private, dummy). */
typedef struct GtIoDirent {
    GtIoStat stat;
    char name[256];
    u32 private_data;
    u32 dummy;
} GtIoDirent;

/* Second base class at +0xA0 (worker object, outside this subsystem). */
typedef struct GtWorker {
    GT_PTR32(const void) vtbl;
    u32 field_04[2];
} GtWorker;

/* Link in the mounted-file-system list. */
typedef struct GtMountLink {
    GT_PTR32(struct GtMountLink) next;
    GT_PTR32(void) owner;
} GtMountLink;

struct GtVol;
/* Primary vtable (0x4D3D60), only the slots this class calls through. */
typedef void (*GtFn_GtVolVtbl_slot_00)(void);
typedef u64 (*GtFn_GtVolVtbl_get_serial)(struct GtVol *);
typedef void (*GtFn_GtVolVtbl_slot_28)(void);
typedef GtString *(*GtFn_GtVolVtbl_node_path)(struct GtVol *, struct GtFsNode *, void *);
typedef struct GtVolFileInfo *(*GtFn_GtVolVtbl_stat_node)(struct GtVolFileInfo *, struct GtVol *, struct GtFsNode *);
typedef u32 (*GtFn_GtVolVtbl_find)(struct GtVol *, struct GtVolFileInfo *, const char *);
typedef void (*GtFn_GtVolVtbl_slot_a8)(void);
typedef u64 (*GtFn_GtVolVtbl_install_size)(struct GtVol *, void *, u32);
typedef struct GtVolVtbl {
    GT_FNPTR32(GtFn_GtVolVtbl_slot_00) slot_00[9];
    GT_FNPTR32(GtFn_GtVolVtbl_get_serial) get_serial;                                     /* 0x24 */
    GT_FNPTR32(GtFn_GtVolVtbl_slot_28) slot_28[29];
    GT_FNPTR32(GtFn_GtVolVtbl_node_path) node_path;               /* 0x9C */
    GT_FNPTR32(GtFn_GtVolVtbl_stat_node) stat_node;                /* 0xA0 */
    GT_FNPTR32(GtFn_GtVolVtbl_find) find; /* 0xA4 */
    GT_FNPTR32(GtFn_GtVolVtbl_slot_a8) slot_a8[10];
    GT_FNPTR32(GtFn_GtVolVtbl_install_size) install_size;                                   /* 0xD0 */
} GtVolVtbl;

/* The volume object (0x4F8 bytes).  0x208..0x22F is the header block (words 1..8 S-boxed on disc). */
typedef struct GtVol {
    GT_PTR32(const GtVolVtbl) vtbl;    /* 0x000 */
    u32 base_04[3];
    u32 limit;                /* 0x010: base-class field set from the mount call (0x7FFFFFFF) */
    u32 base_14[33];
    u32 io_unit;              /* 0x098: base-class field, 0x2800 for packed volumes */
    u32 base_9c;
    GtWorker worker;          /* 0x0A0: second base */
    char vol_path[0x80];      /* 0x0AC: "disc0:/PSP_GAME/USRDIR/GT.VOL" */
    char install_path[0x80];  /* 0x12C: ".../CONTENTS.DAT" on ms0 */
    GT_PTR32(const char) mount_name;   /* 0x1AC: "/" */
    u32 disc_lbn;             /* 0x1B0: GT.VOL st_private[0] (start sector); stored, never read here */
    s32 vol_fd;               /* 0x1B4 */
    GtMutex read_lock;        /* 0x1B8: page cache + hash block */
    GtMutex state_lock;       /* 0x1E0: install state + bitmaps */
    u32 magic;                /* 0x208 */
    u32 header_04;            /* 0x20C: 0xDEADBEEF on the EU disc */
    u32 serial_lo;            /* 0x210: build date, seconds since 2001-01-01 */
    u32 serial_hi;            /* 0x214 */
    u32 toc_block;            /* 0x218: ToCBlockOffset */
    u32 data_block;           /* 0x21C: FileDataBlockOffset */
    u32 bound_count;          /* 0x220: FolderCount = page boundaries */
    u32 toc_length;           /* 0x224 */
    u32 data_chunks;          /* 0x228: TotalDataSize in 64 KiB */
    u32 header_24;            /* 0x22C: copied undecoded */
    u32 hash_first_block;     /* 0x230: 1 */
    u32 block_size;           /* 0x234: 0x800 */
    s32 hash_block_cached;    /* 0x238 */
    GT_PTR32(u8) hash_block;           /* 0x23C: 0x800 bytes = 128 chunk hashes */
    u32 toc_block_index;      /* 0x240: 1 + toc_block */
    u32 toc_offset;           /* 0x244 */
    GT_PTR32(u16) page_bounds;         /* 0x248: bound_count + 1 S-box-decoded u16 */
    GT_PTR32(void) pool_memory;        /* 0x24C: GT_VOL_PAGE_POOL bytes behind page_pool */
    u32 data_block_index;     /* 0x250 */
    u32 data_offset;          /* 0x254 */
    u8 install_valid;         /* 0x258 */
    u8 pad_259[3];
    s32 install_generation;   /* 0x25C: Memory Stick generation last checked */
    s32 install_marker;       /* 0x260: generation of a validated install, else -1 */
    u32 bitmap_bytes;         /* 0x264 */
    GT_PTR32(u8) chunk_checked;        /* 0x268 */
    GT_PTR32(u8) chunk_valid;          /* 0x26C */
    GT_PTR32(u8) chunk_buffer;         /* 0x270: 0x800-byte read buffer */
    u32 install_done;         /* 0x274: bytes copied by the installer */
    u32 install_error;        /* 0x278 */
    u8 install_cancel;        /* 0x27C */
    u8 pad_27d[3];
    GtPool page_pool;         /* 0x280 */
    GT_PTR32(GtPoolBlock) locked_page; /* 0x2D0: block locked by the last volume_get_page */
    GtVolPageSlot pages[GT_VOL_MAX_PAGES]; /* 0x2D4 */
    s32 page_count;           /* 0x4D4 */
    u32 support_module[6];    /* 0x4D8: "libsuppreacc.prx" loader */
    GtMountLink mount;        /* 0x4F0 */
} GtVol;

/* vtables (address points) and the mounted-file-system list head */
extern const GtVolVtbl gtvol_vtable_004d3d60[];
extern GT_PTR32(const void) gtvol_worker_vtable_004d3e40[];
extern GT_PTR32(GtMountLink) gt_mount_list_00573350;

/* Global open-file pool and install-record storage (static init 0x30E490). */
extern GtMutex gtvol_handle_lock_005437f0;
extern u32 gtvol_handle_pool_005437d4[];
extern u8 gtvol_handle_storage_00543554[];
extern GtVolInstallRecord gtvol_install_record_00543500[];
/* EBOOT string constants used by the install helpers (exact image addresses). */
extern const char s_GAMEINST_SAVEDATA_004b0b60[];
extern const char s_GAMEINST_SAVESIZE_004b0b74[];
extern const char s_GameProductNumberShort_004b0b88[];
extern const char s_SaveDataUserIdForGameInstall_004b0ba0[];
extern const char s_ms0__PSP_SAVEDATA_004b0bc0[];
extern u32 gtvol_install_data_param_00543540[];
extern u32 gtvol_install_size_param_005434c0[];

/* ------------------------------------------------------------------------------ */
/* Readable name -> image symbol: this subsystem                                  */
/* ------------------------------------------------------------------------------ */
#define volume_ctor_unused          fn_str_libsuppreacc_prx_0030dac0
#define volume_ctor                 fn_str_libsuppreacc_prx_0030dbf0
#define volume_dtor_unused          FUN_0030dd20
#define volume_dtor                 FUN_0030dd7c
#define volume_delete               FUN_0030ddd8
#define volume_clear_chunk_bitmaps  FUN_0030de3c
#define volume_get_serial           FUN_0030de78
#define volume_owns_path            FUN_0030de84
#define volume_copy_node_path       FUN_0030dea0
#define volume_read_raw             FUN_0030df30
#define volume_open_at              FUN_0030df8c
#define volume_tell                 FUN_0030dff8
#define volume_inflate_page         FUN_0030e02c
#define volume_page_size_class      FUN_0030e05c
#define volume_install_status       FUN_0030e0bc
#define volume_unload_support       FUN_0030e0e0
#define volume_install_reset        FUN_0030e108
#define volume_install_cancel       FUN_0030e118
#define volume_install_error        FUN_0030e124
#define volume_install_size         FUN_0030e12c
#define volume_ms_free_space        FUN_0030e13c
#define volume_install_progress     FUN_0030e174
#define volume_mount                FUN_0030e180
#define volume_stat_node            FUN_0030e1bc
#define volume_decrypt_table        FUN_0030e22c
#define volume_read_varint          FUN_0030e268
#define volume_dir_size             FUN_0030e2c4
#define volume_statics              fn_str_gameinst_savedata_0030e490
#define volume_statics_fini         FUN_0030e564
#define volume_statics_init         FUN_0030e570
#define volume_skip_name            FUN_0030e57c
#define volume_install_invalidate   FUN_0030e5a8
#define volume_mount_unused         FUN_0030e5f0
#define volume_install_dir          fn_str_ms0_psp_savedata_0030e62c
#define volume_install_space_needed fn_str_contents_dat_0030e6bc
#define volume_node_refresh         FUN_0030e784
#define volume_node_path            FUN_0030e84c
#define volume_node_open            FUN_0030e854
#define volume_file_use_disc        FUN_0030e97c
#define volume_file_use_install     FUN_0030e9f4
#define volume_seek                 FUN_0030eabc
#define volume_close                FUN_0030ec14
#define volume_file_close           FUN_0030eca8
#define volume_check_chunk          FUN_0030ed50
#define volume_entry_at             FUN_0030f038
#define volume_search_page          FUN_0030f0d4
#define volume_open_node            FUN_0030f278
#define volume_load_support         fn_str_gameproductnumbershort_0030f358
#define volume_open                 fn_str_contents_dat_0030f388
#define volume_make_install_record  fn_str_contents_dat_0030f6a8
#define volume_get_page             FUN_0030f7e0
#define volume_find                 FUN_0030fb84
#define volume_decrypt_data         FUN_0030fdc8
#define volume_install_run          fn_str_contents_cnf_00310188
#define volume_install_verify       fn_str_contents_cnf_003104f0
#define volume_install_check        FUN_00310708
#define volume_install_generation   FUN_00310724
#define volume_open_data            FUN_003107e0
#define volume_file_open            FUN_00310864
#define volume_file_read            FUN_00310a18
#define path_skip_slashes           FUN_0031f778
#define path_component_end          FUN_0031f7a0

/* ------------------------------------------------------------------------------ */
/* Readable name -> image symbol: helpers outside this subsystem                  */
/* ------------------------------------------------------------------------------ */
#define gt_mutex_init        thunk_FUN_003304b0
#define gt_mutex_destroy     FUN_00324dc4
#define gt_mutex_lock        FUN_003304e0
#define gt_mutex_unlock      FUN_0033057c
#define gt_pool_init         FUN_00327d24
#define gt_pool_setup        FUN_00327918
#define gt_pool_destroy      FUN_00327910
#define gt_pool_alloc        FUN_00327fdc
#define gt_pool_free         FUN_00328124
#define gt_pool_lock         FUN_003281c0
#define gt_pool_unlock       FUN_00328248
#define gt_fs_ctor           FUN_0030d830
#define gt_fs_dtor           FUN_0030d918
#define gt_fs_stat_init      FUN_0030da98
#define gt_fs_node_no_entry  FUN_0030c93c
#define gt_fs_bind_node      FUN_0030cbb4
#define gt_fs_bind_request   FUN_0030c65c
#define gt_fs_drop_request   FUN_0030c4f8
#define gt_worker_ctor       FUN_00309800
#define gt_worker_dtor       FUN_00308eb4
#define gt_operator_delete   FUN_00360654
#define gt_module_init       FUN_0032add4
#define gt_module_load       FUN_0032aeb8
#define gt_module_unload     FUN_0032ae2c
#define gt_alloc             FUN_00311490
#define gt_free              thunk_FUN_00331254
#define gt_free_raw          FUN_00331254
#define gt_malloc            FUN_003275e0
#define gt_memalign          FUN_003274d8
#define gt_memset            FUN_00332018
#define gt_memcmp            FUN_00332170
#define gt_strlen            FUN_00331f60
#define gt_strcmp            FUN_00331fd8
#define gt_strcpy            FUN_00377b6c
#define gt_strncpy           FUN_00378830
#define gt_string_alloc      FUN_00313a88
#define gt_string_cstr       FUN_00313a98
#define gt_string_release    FUN_00313aa8
#define gt_node_new          FUN_00313b84
#define gt_node_addref       FUN_00313a20
#define gt_node_set_path     FUN_00313ae4
#define gt_path_assign       FUN_0031f928
#define gt_path_append       FUN_0031fa70
#define gt_path_strip_mount  FUN_0031f7d8
#define gt_path_is_under     FUN_0031ffa0
#define gt_str_assign        FUN_00318bfc
#define gt_str_append        FUN_00318d8c
#define gt_param_string      FUN_003197f0
#define gt_io_open           FUN_0032fc0c
#define gt_io_close          FUN_0032fa24
#define gt_io_lseek          FUN_0032fb30
#define gt_io_read           FUN_0032fd3c
#define gt_io_read_full      FUN_0032fe50
#define gt_io_load_file      FUN_0032ff44
#define gt_io_error          FUN_0031430c
#define gt_umd_wait          FUN_0032f790
#define gt_umd_release       FUN_0032f77c
#define gt_disc_error_wait   FUN_0032a064
#define gt_ms_status         FUN_00329df4
#define gt_ms_generation     FUN_0033012c
#define gt_ms_free_bytes     FUN_003303d0
#define gt_inflate_init      FUN_00322b74
#define gt_inflate_run       FUN_00320db4
#define gt_handles_init      FUN_004489dc
#define gt_handles_fini      FUN_00448920
#define gt_handle_alloc      FUN_003277d8
#define gt_handle_free       FUN_00327800
#define gt_sd_param_init     FUN_00380c34
#define gt_sd_size_init      FUN_00380c84
#define gt_sd_size_fini      FUN_00380d4c
#define gt_sd_param_fini     FUN_00380d5c

/* ------------------------------------------------------------------------------ */
/* Prototypes: this subsystem (vtable slot offset from 0x4D3D60 in brackets)       */
/* ------------------------------------------------------------------------------ */
void *volume_ctor(GtVol *vol, const char *vol_path, const char *mount_name, u32 limit);
void *volume_ctor_unused(GtVol *vol, const char *vol_path, const char *mount_name, u32 limit);
u32 volume_dtor(GtVol *vol);           /* [0x00] */
u32 volume_dtor_unused(GtVol *vol);
void volume_delete(GtVol *vol);         /* [0x04] */
void volume_mount(GtVol *vol, const char *vol_path, const char *mount_name, u32 limit);
void volume_mount_unused(GtVol *vol, const char *vol_path, const char *mount_name, u32 limit);
void volume_open(GtVol *vol);           /* [0x08] */
void volume_close(GtVol *vol);          /* [0x0C] */
u32 volume_owns_path(GtVol *vol, const char *path);   /* [0x1C] */
u64 volume_get_serial(GtVol *vol);      /* [0x24] */
GtFsNode *volume_open_node(GtVol *vol, const char *path, GtFsNode *node); /* [0x2C] */
u32 volume_node_open(GtVol *vol, GtFsNode *node);     /* [0x48] */
void volume_node_refresh(GtVol *vol, GtFsNode *node); /* [0x50] */
u32 volume_copy_node_path(GtVol *vol, GtFsNode *node, char *dst, u32 cap); /* [0x74] */
s32 volume_file_close(GtVol *vol, GtFsRequest *req);  /* [0x78] */
s32 volume_file_open(GtVol *vol, GtFsRequest *req);   /* [0x7C] */
s32 volume_file_read(GtVol *vol, GtFsRequest *req, GtIoBuffer *buf); /* [0x80] */
s64 volume_seek(GtVol *vol, GtFsRequest *req, s32 whence, s64 offset); /* [0x88] */
s64 volume_tell(GtVol *vol, GtFsRequest *req);        /* [0x8C] */
GtString *volume_node_path(GtVol *vol, GtFsNode *node); /* [0x9C] */
GtVolFileInfo *volume_stat_node(GtVolFileInfo *out, GtVol *vol, GtFsNode *node); /* [0xA0] */
u32 volume_find(GtVol *vol, GtVolFileInfo *out, const char *path); /* [0xA4] */
s32 volume_load_support(GtVol *vol);   /* [0xA8] */
void volume_unload_support(GtVol *vol); /* [0xAC] */
void volume_install_reset(GtVol *vol);  /* [0xB0] */
void volume_install_cancel(GtVol *vol); /* [0xB4] */
u32 volume_install_error(GtVol *vol);   /* [0xB8] */
u32 volume_install_check(GtVol *vol);   /* [0xBC] */
u32 volume_install_run(GtVol *vol);     /* [0xC0] */
s64 volume_ms_free_space(GtVol *vol);   /* [0xC4] */
s64 volume_install_space_needed(GtVol *vol, u32 value2, u32 value3); /* [0xC8] */
u32 volume_install_progress(GtVol *vol);     /* [0xCC] */
u64 volume_install_size(GtVol *vol);    /* [0xD0] */
u32 volume_install_invalidate(GtVol *vol);   /* [0xD4] */

void *volume_clear_chunk_bitmaps(GtVol *vol);
s32 volume_read_raw(GtVol *vol, u32 offset, void *dst, u32 len);
s32 volume_open_at(GtVol *vol, const char *path, u32 offset);
void volume_inflate_page(void *dst, const void *src);
u32 volume_page_size_class(s32 units);
u32 volume_install_status(s32 sce_result);
void volume_decrypt_table(u8 *dst, const u8 *src, u32 len);
u32 volume_read_varint(GT_PTR32(const u8) *pp);
s64 volume_dir_size(const char *path);
void volume_statics(s32 initialize, s32 priority);
void volume_statics_init(void);
void volume_statics_fini(void);
const u8 *volume_skip_name(const u8 *entry);
GtPathBuf *volume_install_dir(GtPathBuf *out);
void volume_file_use_disc(GtVol *vol, GtFsRequest *req);
void volume_file_use_install(GtVol *vol, GtFsRequest *req, s32 generation);
u32 volume_check_chunk(GtVol *vol, u32 chunk);
const u8 *volume_entry_at(const u8 *page, u32 index);
const u8 *volume_search_page(GtVol *vol, const u8 *page, const char *key, u32 key_len);
u32 volume_make_install_record(GtVolInstallRecord *rec, u64 serial);
const u8 *volume_get_page(GtVol *vol, u32 page, u8 depth);
void volume_decrypt_data(u32 offset, u8 *data, u32 len);
u32 volume_install_verify(GtVol *vol);
s32 volume_install_generation(GtVol *vol);
s32 volume_open_data(GtVol *vol, u32 offset_units, s32 *generation);
const char *path_skip_slashes(const char *p);
const char *path_component_end(const char *p);

/* ------------------------------------------------------------------------------ */
/* Prototypes: helpers outside this subsystem                                      */
/* ------------------------------------------------------------------------------ */
void gt_mutex_init(GtMutex *m);
void gt_mutex_destroy(GtMutex *m);
void gt_mutex_lock(GtMutex *m);
void gt_mutex_unlock(GtMutex *m);
void gt_pool_init(GtPool *pool);
void gt_pool_setup(GtPool *pool, GtPoolArena *arena);
void gt_pool_destroy(GtPool *pool);
GtPoolBlock *gt_pool_alloc(GtPool *pool, u32 size);
void gt_pool_free(GtPool *pool, GtPoolBlock *block);
void *gt_pool_lock(GtPool *pool, GtPoolBlock *block);
void gt_pool_unlock(GtPool *pool, GtPoolBlock *block);
void gt_fs_ctor(GtVol *fs);
u32 gt_fs_dtor(GtVol *fs);
void gt_fs_stat_init(GtVolFileInfo *info);
u32 gt_fs_node_no_entry(GtVol *fs, GtFsNode *node);
void gt_fs_bind_node(GtVol *fs, GtFsNode *node);
void gt_fs_bind_request(GtVol *fs, GtFsRequest *req);
void gt_fs_drop_request(GtVol *fs, GtFsRequest *req);
void gt_worker_ctor(GtWorker *worker);
void gt_worker_dtor(GtWorker *worker);
void gt_operator_delete(void *p);
void gt_module_init(void *module, const char *name);
void gt_module_load(void *module);
void gt_module_unload(void *module);
void *gt_alloc(u32 size, u32 flags);
void gt_free(void *p);
void gt_free_raw(void *p);
void *gt_malloc(u32 size);
void *gt_memalign(u32 align, u32 size);
void *gt_memset(void *dst, s32 value, u32 len);
s32 gt_memcmp(const void *a, const void *b, u32 len);
u32 gt_strlen(const char *s);
s32 gt_strcmp(const char *a, const char *b);
void gt_strcpy(char *dst, const char *src);
void gt_strncpy(char *dst, const char *src, u32 len);
GtString *gt_string_alloc(u32 size);
char *gt_string_cstr(GtString *str);
void gt_string_release(GtString *str);
GtFsNode *gt_node_new(void);
void gt_node_addref(GtFsNode *node);
void gt_node_set_path(GtFsNode *node, GtString *str);
GtPathBuf *gt_path_assign(GtPathBuf *pb, const char *s);
GtPathBuf *gt_path_append(GtPathBuf *pb, const char *s);
const char *gt_path_strip_mount(const char *mount, const char *path);
u32 gt_path_is_under(const char *mount, const char *path);
void gt_str_assign(GtPathBuf *pb, const char *s);
void gt_str_append(GtPathBuf *pb, const char *s);
const char *gt_param_string(const char *key, u32 index);
s32 gt_io_open(const char *path, s32 flags, s32 mode);
s32 gt_io_close(s32 fd);
s64 gt_io_lseek(s32 fd, s64 offset, s32 whence);
s32 gt_io_read(s32 fd, void *dst, u32 len);
s32 gt_io_read_full(s32 fd, void *dst, u32 len);
s32 gt_io_load_file(const char *path, u32, s32, s32, void *dst, u32 len, s32 *status);
s32 gt_io_error(s32 sce_result);
void gt_umd_wait(const char *path);
void gt_umd_release(void);
void gt_disc_error_wait(void);
u32 gt_ms_status(void);
s32 gt_ms_generation(void);
s64 gt_ms_free_bytes(void);
void gt_inflate_init(void *stream, void *dst, const void *src, u32 flags);
void gt_inflate_run(void *stream);
void gt_handles_init(void *pool, void *storage, u32 bytes, u32 item);
void gt_handles_fini(void *pool);
void *gt_handle_alloc(void *pool, u32 flags);
void gt_handle_free(void *pool, void *item);
void gt_sd_param_init(void *param, const char *name, void *value);
void gt_sd_size_init(void *param, const char *name, u32 size);
void gt_sd_size_fini(void *param);
void gt_sd_param_fini(void *param);

/* firmware imports (registry names) */
s32 sceIoGetstat(const char *path, void *stat);
s32 sceIoDopen(const char *path);
s32 sceIoDread(s32 fd, void *dirent);
s32 sceIoDclose(s32 fd);
void sceKernelDcacheWritebackRange(const void *p, u32 size);
/* libsuppreacc.prx (install savedata support) exports, NID-named */
s32 scesupPreAcc_0x049d3ece(void);
s32 scesupPreAcc_0x86debd66(const char *product);
s32 scesupPreAcc_0x7ada3927(const char *user_id);
s32 scesupPreAcc_0x2ec3f4d9(const char *user_id);
s32 scesupPreAcc_0xb03ff882(const char *name);
s32 scesupPreAcc_0xa0eaf444(void);
s32 scesupPreAcc_0x110e318b(void);
s32 scesupPreAcc_0xad639111(const char *name, const void *data, u32 len);

#endif /* GT_VOL_H */
