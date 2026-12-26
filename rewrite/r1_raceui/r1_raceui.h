/* Gran Turismo PSP EBOOT - Range 1 calendar/organizer/race UI rewrites. */
#ifndef GT_R1_RACEUI_H
#define GT_R1_RACEUI_H
#include "../r1_core/r1_common.h"

/* Adhoc registration slots (EBOOT .bss addresses live behind these externs). */
extern GT_PTR32(GtAdhocClass) r1_raceui_adhoc_mcalendar_slot_004dea94;
extern GT_PTR32(GtAdhocClass) r1_raceui_adhoc_mgadgetcondition_slot_004dec70;
extern GT_PTR32(GtAdhocClass) r1_raceui_adhoc_morganizer_slot_004deb54;

/* Static Adhoc class registration callbacks. */
GtAdhocClass *adhoc_mcalendar(void);
GtAdhocClass *adhoc_mgadgetcondition(void);
GtAdhocClass *adhoc_morganizer(void);

/* Calendar garage-event record copied into the calendar by 0x00014168. */
typedef struct R1RaceGarageEvent {
    u32 event_id;            /* +0x00 */
    u8 flag;                 /* +0x04 */
    u8 kind;                 /* +0x05 */
    u8 pad_06[2];            /* +0x06 */
    u32 value_08;            /* +0x08 */
    u8 byte_0c;              /* +0x0c */
    u8 pad_0d[3];            /* +0x0d */
    u32 value_10;            /* +0x10 */
    char message[128];       /* +0x14 */
} R1RaceGarageEvent;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(R1RaceGarageEvent) == 0x94, "R1RaceGarageEvent size");
_Static_assert(offsetof(R1RaceGarageEvent, value_08) == 0x08, "value_08");
_Static_assert(offsetof(R1RaceGarageEvent, byte_0c) == 0x0c, "byte_0c");
_Static_assert(offsetof(R1RaceGarageEvent, message) == 0x14, "message");
#endif

/* Calendar object: 0x14-byte HObject header followed by 0x94-byte event records.
 * header.field_0c is the index base added before the single 100-entry wrap;
 * header.field_10 is the signed valid count (0 <= index < count). Records start at +0x14. */
typedef struct R1CalendarEventTable {
    GtObjectPrefix header;          /* +0x00 */
    R1RaceGarageEvent events[];     /* +0x14, each record 0x94 bytes */
} R1CalendarEventTable;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(offsetof(R1CalendarEventTable, events) == 0x14, "calendar events array");
#endif

extern void *r1_raceui_strncpy_00378830(void *dst, const char *src, u32 count);
extern void r1_raceui_add_garage_event_00014168(void *calendar, void *event);
void mcalendar_putgaragee_callee(void *calendar, u32 event_id, u8 kind, u32 a3,
                                 u32 value_08, u32 t1, u8 byte_0c, u32 value_10,
                                 GT_PTR32(const char) *source_slot);

/* Event record for type 2 (0x00014264). */
typedef struct R1RaceEvent2 {
    u32 event_id;            /* +0x00 */
    u8 flag;                 /* +0x04 */
    u8 kind;                 /* +0x05 */
    u8 byte_06;              /* +0x06 */
    u8 byte_07;              /* +0x07 */
    u32 field_08;            /* +0x08 */
    u8 rest[0x88];           /* +0x0c */
} R1RaceEvent2;

/* Event record for type 3 (0x00014210). */
typedef struct R1RaceEvent3 {
    u32 event_id;            /* +0x00 */
    u8 flag;                 /* +0x04 */
    u8 kind;                 /* +0x05 */
    u8 pad_06[2];            /* +0x06 */
    u32 field_08;            /* +0x08 */
    u8 field_0c;             /* +0x0c */
    u8 pad_0d[3];            /* +0x0d */
    u32 field_10;            /* +0x10 */
    u8 field_14;             /* +0x14 */
    u8 pad_15[3];            /* +0x15 */
    u32 field_18;            /* +0x18 */
    u32 field_1c;            /* +0x1c */
    u8 rest[0x74];           /* +0x20 */
} R1RaceEvent3;

/* Pointer slot used by the organizer report wrappers. */
typedef struct R1RacePointerSlot {
    GT_PTR32(const void) value;       /* +0x00 */
} R1RacePointerSlot;

/* Organizer with the race-sort pointer at +0x18. */
typedef struct R1RaceOrganizer {
    GtObjectPrefix header;   /* +0x00 */
    u8 reserved_14[4];       /* +0x14 */
    u32 field_18;            /* +0x18 */
} R1RaceOrganizer;

#ifdef GT_R1_32BIT_LAYOUT
_Static_assert(sizeof(R1RaceEvent2) == 0x94, "R1RaceEvent2 size");
_Static_assert(sizeof(R1RaceEvent3) == 0x94, "R1RaceEvent3 size");
_Static_assert(sizeof(R1RacePointerSlot) == 4, "R1RacePointerSlot size");
_Static_assert(offsetof(R1RaceOrganizer, field_18) == 0x18, "field_18");
#endif

void MOrganizer_clearNetworkGameInformation(void);
u32 fn_str_mcalendar_000_callee(u32 *slot);
u32 mcalendar_incdate_callee(u32 *value);
void mcalendar_putruncour_callee(void *calendar, u32 event_id, u32 field_10, u32 a3,
                                 u8 field_14, u32 t1, u32 field_18, u32 t3,
                                 u8 field_05, u8 field_08, u8 field_0c, u32 field_1c);
void mcalendar_putrunlice_callee(void *calendar, u32 event_id, u32 f05_word, u32 f06_word, u32 f07_word,
                                 u32 field_08);
u32 mcalendar_today_callee(u32 *source, u32 *out_day, u32 *out_month, u32 *out_year);
const char *mcalendar_eventname_00013934(const u8 *self);
R1RaceGarageEvent *mcalendar_eventslot_00013dd0(R1CalendarEventTable *calendar, s32 index);
void *morganizer_getperson_callee(GtObjectPrefix *owner);
void *morganizer_getracedi_callee(GtObjectPrefix *owner);
void *morganizer_getracedi_callee_e1f4(GtObjectPrefix *owner);
u32 morganizer_getraceso_callee(R1RaceOrganizer *self);
u32 morganizer_getraceso_callee_1ab8(GT_PTR32(void) *slot, GT_PTR32(void) *source);
void wrap_sceimposesetlan_caller(void);

#endif
