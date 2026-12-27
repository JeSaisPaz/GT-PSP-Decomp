// G3 readable C VM adapter: host support layer for rewrite/adhoc and the standalone
// direct-fixture runner. The rewritten readable VM (loaders, reader, instruction
// handlers, vm_step/thread_run) executes the bytecode; this file supplies the
// EBOOT core helpers that are not yet rewritten (allocator, COW strings, symbols,
// holders/refcounts, value/object vtables, instruction constructors) using the
// native layouts from rewrite/adhoc/adhoc.h.
#define _Static_assert static_assert
extern "C" {
#include "adhoc.h"
}

#include "adhoc/gtts_redirect.hpp"
#include "adhoc/gtts_bridge.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <csetjmp>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// Guest-layout fields hold 32-bit low-4GB addresses (rewrite/include/gt_types.h).
template <class T> T* gp(u32 slot) { return static_cast<T*>(gt_ptr_from_u32(slot)); }
inline u32 gslot(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
template <class F> F gfn(u32 slot) { return reinterpret_cast<F>(static_cast<uintptr_t>(slot)); }
template <class F> u32 gfn_slot(F f) { return static_cast<u32>(reinterpret_cast<uintptr_t>(f)); }
// A guest slot is a 4-byte pointer word; native locals passed by address hold the same value in their low 4 bytes.
inline u32 sget(const void* slot) { u32 v; std::memcpy(&v, slot, 4); return v; }
inline void sset(void* slot, u32 v) { std::memcpy(slot, &v, 4); }
template <class T> T* pget(const void* slot) { return gp<T>(sget(slot)); }
inline void pset(void* slot, const void* p) { sset(slot, gslot(p)); }
template <class T> const GtAdhocValueVtbl* vtblp(const T* o) { return gp<const GtAdhocValueVtbl>(o->vtbl); }
template <class T> const GtAdhocFrameEntryVtbl* fvtblp(const T* o) { return gp<const GtAdhocFrameEntryVtbl>(o->vtbl); }

// ---- diagnostics --------------------------------------------------------------
std::string g_last_error;
int g_error_flag = 0;
std::string g_error_code;
bool g_error_has_position = false;
int g_error_pc = -1;
int g_error_line = -1;
std::string g_error_frame;
GtAdhocThread* g_readable_error_thread = nullptr;
std::jmp_buf g_recover_jmp;
bool g_recover_active = false;

void readable_fail(const std::string& msg) {
    g_last_error = msg;
    g_error_flag = 1;
}

void readable_raise(const std::string& code, const std::string& msg, int pc, int line,
                    const std::string& frame) {
    if (std::getenv("GT_READABLE_DEBUG")) std::fprintf(stderr, "DBG raise %s %s pc=%d line=%d\n", code.c_str(), msg.c_str(), pc, line);
    g_last_error = msg;
    g_error_code = code;
    g_error_has_position = true;
    g_error_pc = pc;
    g_error_line = line;
    g_error_frame = frame;
    g_error_flag = 1;
    if (g_recover_active) std::longjmp(g_recover_jmp, 1);
}

bool readable_last_instruction_context(int want_opcode, int* pc, int* line) {
    GtAdhocThread* f = g_readable_error_thread;
    GtAdhocCode* code = f ? gp<GtAdhocCode>(f->code) : nullptr;
    GtAdhocInst* inst = code ? gp<GtAdhocInst>(code->inst) : nullptr;
    // The instruction list holds guest pointers, 4 bytes each.
    u32* pc_slot = f ? gp<u32>(f->pc) : nullptr;
    if (!f || !code || !inst || !pc_slot) return false;
    u32* begin = gp<u32>(inst->instr_begin);
    if (pc_slot <= begin) return false;
    GtAdhocInstr* failing = gp<GtAdhocInstr>(pc_slot[-1]);
    int op = failing ? static_cast<int>(failing->opcode_line & 0xFFu) : -1;
    if (want_opcode >= 0 && op != want_opcode) return false;
    if (pc) *pc = static_cast<int>(pc_slot - begin) - 1;
    if (line) *line = static_cast<int>(f->line);
    return true;
}

// ---- allocator -----------------------------------------------------------------
// Allocations carry headroom so native-layout value objects constructed through
// guest-sized gt_alloc requests (e.g. 0x18 for GtAdhocValue) stay in bounds.
constexpr size_t kAllocHeadroom = 96;

// ---- COW strings ---------------------------------------------------------------
bool is_empty_string(const GtAdhocString* s) {
    return s == nullptr || reinterpret_cast<const char*>(s) == reinterpret_cast<const char*>(gt_adhoc_empty_rep_00570fd0 + 0xC);
}

u32 str_len(GtAdhocString* s) {
    if (is_empty_string(s)) return 0;
    return GT_STRING_LEN(s);
}

void str_retain(GtAdhocString* s) {
    if (!is_empty_string(s)) gt_atomic_add((char*)s - 4, 1);
}

void str_release_slot_value(GtAdhocString* s, void* alloc_tmp = nullptr) {
    if (!is_empty_string(s)) {
        if (gt_atomic_add((char*)s - 4, -1) < 1) {
            gt_string_rep_destroy(GT_STRING_REP(s), alloc_tmp);
        }
    }
}

GtAdhocString* str_alloc(const char* data, u32 len) {
    if (len == 0) return gt_adhoc_empty_string;
    auto* rep = static_cast<GtAdhocStringRep*>(std::calloc(1, sizeof(GtAdhocStringRep) + len + 1));
    rep->length = len;
    rep->capacity = len;
    rep->refs = -1; // libstdc++ COW: negative refcount = unshared
    if (data != nullptr && len > 0) std::memcpy(rep->chars, data, len);
    rep->chars[len] = '\0';
    return rep->chars;
}

// Assign a COW string slot from another slot: unshared sources are copied, shared
// sources keep their positive refcount incremented.
void str_slot_copy(void* dst, const void* src) {
    if (dst == src) return;
    GtAdhocString* s = src ? pget<GtAdhocString>(src) : nullptr;
    GtAdhocString* copy = nullptr;
    if (is_empty_string(s)) {
        copy = gt_adhoc_empty_string;
    } else if (GT_STRING_REFCOUNT(s) < 0) {
        copy = str_alloc(reinterpret_cast<const char*>(s), GT_STRING_LEN(s));
    } else {
        gt_atomic_add((char*)s - 4, 1);
        copy = s;
    }
    if (dst) {
        GtAdhocString* old = pget<GtAdhocString>(dst);
        str_release_slot_value(old);
        pset(dst, copy);
    } else {
        str_release_slot_value(copy);
    }
}

// ---- symbols -------------------------------------------------------------------
struct SymbolTable {
    std::unordered_map<std::string, GtAdhocSymbol*> interned;
};
SymbolTable& symbols() {
    static SymbolTable t;
    return t;
}

GtAdhocSymbol* intern_symbol(const char* text, u32 len) {
    std::string key(text ? text : "", len);
    auto& t = symbols();
    auto it = t.interned.find(key);
    if (it != t.interned.end()) return it->second;
    auto* sym = static_cast<GtAdhocSymbol*>(std::calloc(1, sizeof(GtAdhocSymbol)));
    sym->refs = 1;
    sym->text = gslot(str_alloc(key.data(), static_cast<u32>(key.size())));
    sym->field_08 = 0;
    t.interned.emplace(key, sym);
    return sym;
}

GtAdhocObject* g_nil_holder = nullptr; // nil is represented by a null holder pointer

// ---- vectors -------------------------------------------------------------------
struct VecTriple {
    u32 begin;
    u32 end;
    u32 cap;
};

template <typename T>
struct TypedVec {
    T* begin;
    T* end;
    T* cap;
};

void* vec_reserve(void* vec_ptr, size_t elem_size, size_t need, size_t add, bool fill) {
    auto* v = static_cast<VecTriple*>(vec_ptr);
    auto* begin = gp<unsigned char>(v->begin);
    auto* end = gp<unsigned char>(v->end);
    auto* cap = gp<unsigned char>(v->cap);
    size_t count = elem_size ? static_cast<size_t>(end - begin) / elem_size : 0;
    size_t total = count + add;
    if (total < need) total = need;
    if (total > static_cast<size_t>(cap - begin) / elem_size) {
        size_t new_cap = std::max<size_t>(total, std::max<size_t>(count * 2, 4));
        auto* nbegin = static_cast<unsigned char*>(std::realloc(begin, new_cap * elem_size));
        if (nbegin == nullptr) {
            readable_fail("vector allocation failed");
            return begin;
        }
        v->begin = gslot(nbegin);
        v->end = gslot(nbegin + count * elem_size);
        v->cap = gslot(nbegin + new_cap * elem_size);
        begin = nbegin;
        end = nbegin + count * elem_size;
        cap = nbegin + new_cap * elem_size;
    }
    (void)fill;
    return end;
}

void param_copy(GtAdhocParam* dst, const GtAdhocParam* src) {
    std::memset(dst, 0, sizeof(*dst));
    dst->name = src->name;
    if (gp<GtAdhocSymbol>(dst->name) != nullptr) gt_symbol_addref(gp<GtAdhocSymbol>(dst->name));
    dst->local_index = src->local_index;
    u32 copy = src->value;
    gt_holder_copy_272abc(&dst->value, &copy);
}

void param_release(GtAdhocParam* p) {
    if (p->name != 0) {
        u32 s = p->name;
        gt_symbol_release_slot(&s);
        p->name = 0;
    }
    gt_holder_release(&p->value);
    p->value = 0;
}

}  // namespace

static const GtAdhocValueVtbl* readable_array_vtable();
namespace {
extern const GtAdhocValueVtbl g_vt_hstring;
extern const GtAdhocValueVtbl g_vt_void;
extern const GtAdhocValueVtbl g_vt_local;
extern const GtAdhocValueVtbl g_vt_map;
extern const GtAdhocValueVtbl g_vt_double;
struct LocalSlotObj {
    GtAdhocObject base;
    GtAdhocObject* stored;
};
struct AssertTargetObj {
    GtAdhocObject base;
};
void vt_assert_target_assign_copy(GtAdhocObject* self, void* out_slot);
void vt_assert_target_assign_from(GtAdhocObject* self, void* slots);
u32 vt_assert_target_is_defined(GtAdhocObject* self);
extern const GtAdhocValueVtbl g_vt_assert_target;
struct MapObj {
    GtAdhocObject base;
    u32 count;
    GtAdhocObject* keys[64];
    GtAdhocObject* values[64];
};
struct ClosureObj {
    GtAdhocObject base;
    GtAdhocObject* code_obj;
};
const GtAdhocValueVtbl* readable_map_vtable_slot();
extern const GtAdhocValueVtbl g_vt_closure;
extern const GtAdhocValueVtbl g_vt_generic;
GtAdhocObject* readable_make_native_fn(const char* name);
GtAdhocObject* readable_make_map_attr(MapObj* map, const char* key);
GtAdhocObject* readable_make_module_attr(const char* key);
GtAdhocObject* readable_make_value_attr(const char* key, GtAdhocObject* value);
bool readable_find_scope_attribute(GtAdhocObject* scope, const char* name, GtAdhocObject** value_out);
void readable_define_scope_attribute(GtAdhocObject* scope, const char* name, GtAdhocObject* value);
GtAdhocObject* readable_global_var(const char* name);
void readable_clear_global_vars();
GtAdhocObject* readable_make_builtin(const char* name, GtAdhocObject* receiver);
GtAdhocObject* readable_find_or_make_class(const char* name);
GtAdhocObject* readable_make_bound_method(GtAdhocObject* instance, const char* key);
GtAdhocObject* readable_make_super_method(GtAdhocObject* instance, const char* key);
GtAdhocObject* readable_current_receiver();
void readable_class_define_handler(GtAdhocInstr* instr, GtAdhocThread* f);
void readable_method_define_handler(GtAdhocInstr* instr, GtAdhocThread* f);
void readable_leave_handler(GtAdhocInstr* instr, GtAdhocThread* f);
void readable_module_define_handler(GtAdhocInstr* instr, GtAdhocThread* f);
void readable_require_handler(GtAdhocInstr* instr, GtAdhocThread* f);
GtAdhocObject* readable_find_module(const char* name);
const GtAdhocValueVtbl* instance_vtable();
const GtAdhocValueVtbl* module_vtable();
const GtAdhocValueVtbl* class_vtable();
}

extern "C" {

// ---- memory / utility ----------------------------------------------------------
void* gt_alloc(u32 size, u32 /*align*/) {
    void* p = std::calloc(1, static_cast<size_t>(size) + kAllocHeadroom);
    if (p == nullptr) readable_fail("gt_alloc out of memory");
    return p;
}

void gt_free_257c54(void* ptr, u32 /*size*/, u32 /*align*/) {
    std::free(ptr);
}

void gt_free(void* ptr, u32 /*size*/, u32 /*align*/) {
    std::free(ptr);
}

void gt_assert_fail(const char* message) {
    // EBOOT 0x00257b7c is an empty release-build assert stub; when an EBOOT
    // handler reaches an assert it continues and faults on the null object.
    // Report the canonical EBOOT assert-fault class instead of a host-invented
    // BAD_*/NULL_* result.
    int pc = -1, line = -1;
    readable_last_instruction_context(-1, &pc, &line);
    if (std::getenv("GT_READABLE_DEBUG"))
        std::fprintf(stderr, "DBG assert msg=%s pc=%d line=%d\n", message ? message : "(null)", pc, line);
    readable_raise("EBOOT_ASSERT", message ? message : "", pc, line, "");
}

s32 gt_atomic_add(void* value, s32 delta) {
    return __atomic_add_fetch(static_cast<s32*>(value), delta, __ATOMIC_SEQ_CST);
}

s32 gt_memcmp(const void* a, const void* b, u32 n) {
    return std::memcmp(a, b, n);
}

u32 gt_parse_uint(const char* text, u32 /*base*/, u32 radix) {
    if (radix == 0) radix = 10;
    u32 v = 0;
    for (const char* p = text; *p; ++p) {
        int d = -1;
        if (*p >= '0' && *p <= '9') d = *p - '0';
        else if (*p >= 'a' && *p <= 'z') d = *p - 'a' + 10;
        else if (*p >= 'A' && *p <= 'Z') d = *p - 'A' + 10;
        if (d < 0 || static_cast<u32>(d) >= radix) break;
        v = v * radix + static_cast<u32>(d);
    }
    return v;
}

u32 gt_strlen(const char* text) {
    return text ? static_cast<u32>(std::strlen(text)) : 0;
}

// ---- COW strings ---------------------------------------------------------------
GtAdhocString gt_adhoc_empty_rep_00570fd0[12] = {0};

void gt_string_rep_destroy(void* rep, void*) {
    if (rep == nullptr) return;
    if (rep == static_cast<void*>(gt_adhoc_empty_rep_00570fd0)) return;
    std::free(rep);
}

void gt_string_from_cstr(void* out_slot, const char* text, void*) {
    pset(out_slot, str_alloc(text, text ? static_cast<u32>(std::strlen(text)) : 0));
}

void gt_string_assign(void* dst_slot, void* src_slot) {
    str_slot_copy(dst_slot, src_slot);
}

void gt_string_assign_cstr(void* dst_slot, const char* src, u32 n) {
    GtAdhocString* old = pget<GtAdhocString>(dst_slot);
    pset(dst_slot, str_alloc(src, n));
    str_release_slot_value(old);
}

void gt_string_append_slot(void* dst_slot, void* src_slot, void* extra_slot) {
    if (!dst_slot) return;
    GtAdhocString* src = src_slot ? pget<GtAdhocString>(src_slot) : nullptr;
    GtAdhocString* extra = extra_slot ? pget<GtAdhocString>(extra_slot) : nullptr;
    std::string out;
    auto append_one = [&](GtAdhocString* s) {
        if (!is_empty_string(s) && s) out.append(reinterpret_cast<const char*>(s), GT_STRING_LEN(s));
    };
    append_one(extra);
    append_one(src);
    GtAdhocString* tmp = str_alloc(out.data(), static_cast<u32>(out.size()));
    str_slot_copy(dst_slot, &tmp);
    str_release_slot_value(tmp);
}
u32* gt_string_append_slot_00385054(u32* dst, u32* src) {
    gt_string_append_slot(dst, src, src);
    return dst;
}
void gt_string_clear(void* slot) {
    GtAdhocString* old = pget<GtAdhocString>(slot);
    str_release_slot_value(old);
    pset(slot, gt_adhoc_empty_string);
}

void gt_string_erase(void* slot, u32 size, u32 /*extra*/) {
    GtAdhocString* old = pget<GtAdhocString>(slot);
    pset(slot, str_alloc(nullptr, size));
    str_release_slot_value(old);
}

// ---- symbol runtime ------------------------------------------------------------
u32 gt_holder_null_symbol_004f2fdc = 0;
u32 gt_global_symbol_004f3008 = 0;
u32 gt_global_symbol_004f2fe8 = 0;
u32 gt_global_symbol_004f2fe0 = 0;
u32 gt_global_symbol_004f2fc4 = 0;
u32 gt_global_symbol_004f2fc0 = 0;
u32 gt_global_symbol_004f2f9c = 0;
u32 gt_holder_null_004f2ed8 = 0;
u32 gt_holder_nil_004f2fd0 = 0;
u32 gt_symbol_004f2fd4 = 0;

void gt_symbol_addref(GtAdhocSymbol* sym) {
    if (sym != nullptr) sym->refs += 1;
}

void gt_symbol_release(GtAdhocSymbol* sym) {
    if (sym != nullptr && sym->refs > 0) sym->refs -= 1;
}

void gt_symbol_retain_copy(void* dst, void* src) {
    GtAdhocSymbol* s = src ? pget<GtAdhocSymbol>(src) : nullptr;
    if (s != nullptr) s->refs += 1;
    if (dst) pset(dst, s);
}

void gt_symbol_assign(void* dst, void* src) {
    GtAdhocSymbol* s = src ? pget<GtAdhocSymbol>(src) : nullptr;
    if (s != nullptr) s->refs += 1;
    GtAdhocSymbol* old = dst ? pget<GtAdhocSymbol>(dst) : nullptr;
    if (old != nullptr && old->refs > 0) old->refs -= 1;
    if (dst) pset(dst, s);
}

void gt_symbol_release_slot(void* slot) {
    GtAdhocSymbol* s = slot ? pget<GtAdhocSymbol>(slot) : nullptr;
    if (s != nullptr && s->refs > 0) s->refs -= 1;
}

GtAdhocSymbol* gt_symbol_intern(u32* name_slot) {
    GtAdhocString* s = name_slot ? gp<GtAdhocString>(*name_slot) : nullptr;
    return intern_symbol(s ? reinterpret_cast<const char*>(s) : "", s ? str_len(s) : 0);
}

void gt_symbol_from_string(u32* out, void* name_slot) {
    GtAdhocString* s = name_slot ? pget<GtAdhocString>(name_slot) : nullptr;
    GtAdhocSymbol* sym = intern_symbol(s ? reinterpret_cast<const char*>(s) : "", s ? str_len(s) : 0);
    sym->refs += 1;
    if (out) pset(out, sym);
}

void gt_symbol_default(u32* out) {
    if (out) {
        GtAdhocSymbol* s = intern_symbol("", 0);
        s->refs += 1;
        pset(out, s);
    }
}

void gt_symbol_vec_ctor_one(GtAdhocSymbolVec* vec, void* sym_slot) {
    GtAdhocSymbol* sym = sym_slot ? pget<GtAdhocSymbol>(sym_slot) : nullptr;
    u32* mem = static_cast<u32*>(std::calloc(1, sizeof(u32)));
    mem[0] = gslot(sym);
    if (sym) sym->refs += 1;
    vec->begin = gslot(mem);
    vec->end = gslot(mem + 1);
    vec->cap = gslot(mem + 1);
}

void gt_symbol_vec_assign(GtAdhocSymbolVec* dst, const GtAdhocSymbolVec* src) {
    if (!dst) return;
    size_t count = src && src->begin && src->end ? static_cast<size_t>((src->end - src->begin) / sizeof(u32)) : 0;
    u32* mem = nullptr;
    if (count > 0) {
        mem = static_cast<u32*>(std::calloc(count, sizeof(u32)));
        const u32* src_begin = gp<u32>(src->begin);
        for (size_t i = 0; i < count; ++i) {
            mem[i] = src_begin[i];
            GtAdhocSymbol* sym = gp<GtAdhocSymbol>(mem[i]);
            if (sym) sym->refs += 1;
        }
    }
    dst->begin = gslot(mem);
    dst->end = gslot(mem ? mem + count : nullptr);
    dst->cap = dst->end;
}

void gt_symbol_vec_destroy(GtAdhocSymbolVec* vec) {
    if (!vec) return;
    u32* begin = gp<u32>(vec->begin);
    u32* end = gp<u32>(vec->end);
    if (begin) {
        for (u32* p = begin; p < end; ++p) {
            GtAdhocSymbol* s = gp<GtAdhocSymbol>(*p);
            if (s) gt_symbol_release(s);
        }
        std::free(begin);
    }
    vec->begin = vec->end = vec->cap = 0;
}

// ---- vector helpers ------------------------------------------------------------
void gt_vector_destroy_str(void* first, void* last) {
    auto* a = static_cast<u32*>(first);
    auto* b = static_cast<u32*>(last);
    for (u32* p = a; p && p < b; ++p) str_release_slot_value(gp<GtAdhocString>(*p));
}

void gt_vector_erase_str(void* vec, void* first, void* last) {
    auto* v = static_cast<VecTriple*>(vec);
    auto* a = static_cast<u32*>(first);
    auto* b = static_cast<u32*>(last);
    for (u32* p = a; p < b; ++p) str_release_slot_value(gp<GtAdhocString>(*p));
    size_t n = static_cast<size_t>(b - a);
    if (n > 0) {
        auto* end = gp<u32>(v->end);
        std::memmove(a, b, static_cast<size_t>(reinterpret_cast<char*>(end) - reinterpret_cast<char*>(b)));
        v->end = gslot(reinterpret_cast<char*>(end) - n * sizeof(u32));
    }
}

void gt_vector_fill_insert_str(void* vec, void* pos, u32 n, const void* value) {
    if (n == 0) return;
    auto* v = static_cast<VecTriple*>(vec);
    auto* begin = gp<u32>(v->begin);
    auto* end = gp<u32>(v->end);
    auto* at = static_cast<u32*>(pos);
    size_t idx = static_cast<size_t>(at - begin);
    vec_reserve(vec, sizeof(u32), idx + n, n, true);
    begin = gp<u32>(v->begin);
    end = gp<u32>(v->end);
    at = begin + idx;
    GtAdhocString* fill = value ? pget<GtAdhocString>(value) : gt_adhoc_empty_string;
    std::memmove(at + n, at, static_cast<size_t>(reinterpret_cast<char*>(end) - reinterpret_cast<char*>(at)));
    for (u32 i = 0; i < n; ++i) {
        at[i] = gslot(gt_adhoc_empty_string);
        GtAdhocString* tmp = fill;
        str_slot_copy(&at[i], &tmp);
    }
    v->end = gslot(reinterpret_cast<char*>(end) + n * sizeof(u32));
}

void gt_vector_fill_insert_sym(void* vec, void* pos, u32 n, const void* value) {
    if (n == 0) return;
    auto* v = static_cast<VecTriple*>(vec);
    auto* begin = gp<u32>(v->begin);
    auto* end = gp<u32>(v->end);
    auto* at = static_cast<u32*>(pos);
    size_t idx = static_cast<size_t>(at - begin);
    vec_reserve(vec, sizeof(u32), idx + n, n, true);
    begin = gp<u32>(v->begin);
    end = gp<u32>(v->end);
    at = begin + idx;
    GtAdhocSymbol* fill = value ? pget<GtAdhocSymbol>(value) : nullptr;
    std::memmove(at + n, at, static_cast<size_t>(reinterpret_cast<char*>(end) - reinterpret_cast<char*>(at)));
    for (u32 i = 0; i < n; ++i) {
        at[i] = gslot(fill);
        if (fill) fill->refs += 1;
    }
    v->end = gslot(reinterpret_cast<char*>(end) + n * sizeof(u32));
}

void gt_vector_erase_sym(void* vec, void* first, void* last) {
    auto* v = static_cast<VecTriple*>(vec);
    auto* a = static_cast<u32*>(first);
    auto* b = static_cast<u32*>(last);
    for (u32* p = a; p < b; ++p) if (gp<GtAdhocSymbol>(*p)) gt_symbol_release(gp<GtAdhocSymbol>(*p));
    size_t n = static_cast<size_t>(b - a);
    if (n > 0) {
        auto* end = gp<u32>(v->end);
        std::memmove(a, b, static_cast<size_t>(reinterpret_cast<char*>(end) - reinterpret_cast<char*>(b)));
        v->end = gslot(reinterpret_cast<char*>(end) - n * sizeof(u32));
    }
}

void gt_vector_reserve_instr(void* vec, u32 n) {
    auto* v = static_cast<VecTriple*>(vec);
    auto* begin = gp<u32>(v->begin);
    auto* end = gp<u32>(v->end);
    size_t count = static_cast<size_t>(end - begin);
    if (n <= count) return;
    vec_reserve(vec, sizeof(u32), n, n - count, true);
}

void gt_vector_insert_instr(void* vec, void* pos, void* value) {
    auto* v = static_cast<VecTriple*>(vec);
    auto* begin = gp<u32>(v->begin);
    auto* end = gp<u32>(v->end);
    auto* at = static_cast<u32*>(pos);
    size_t idx = static_cast<size_t>(at - begin);
    vec_reserve(vec, sizeof(u32), idx + 1, 1, true);
    begin = gp<u32>(v->begin);
    at = begin + idx;
    end = gp<u32>(v->end);
    if (at != end) {
        std::memmove(at + 1, at, static_cast<size_t>(reinterpret_cast<char*>(end) - reinterpret_cast<char*>(at)));
    }
    at[0] = sget(value);
    v->end = gslot(end + 1);
}

void gt_vector_erase_instr(void* vec, void* first, void* last) {
    auto* v = static_cast<VecTriple*>(vec);
    auto* a = static_cast<char*>(first);
    auto* b = static_cast<char*>(last);
    auto* end = gp<char>(v->end);
    size_t n = static_cast<size_t>(b - a);
    if (n > 0) {
        std::memmove(a, b, static_cast<size_t>(end - b));
        v->end = gslot(end - n);
    }
}

void gt_vector_insert_ctrl(void* vec, void* pos, void* value) {
    gt_vector_insert_instr(vec, pos, value);
}

void gt_vector_reserve_ctrl(void* vec, u32 n) {
    gt_vector_reserve_instr(vec, n);
}

void gt_vector_insert_holder(void* vec, void* pos, void* value) {
    gt_vector_insert_instr(vec, pos, value);
}

void gt_string_vector_ctor_range(void* vec, u32 n, void* value, void*) {
    (void)vec;
    if (n == 0) return;
    auto* base = static_cast<u32*>(vec);
    GtAdhocString* fill = value ? pget<GtAdhocString>(value) : gt_adhoc_empty_string;
    for (u32 i = 0; i < n; ++i) {
        base[i] = gslot(gt_adhoc_empty_string);
        GtAdhocString* tmp = fill;
        str_slot_copy(&base[i], &tmp);
    }
}

void gt_vector_fill_insert_param(void* vec, void* pos, u32 n, const void* value) {
    if (n == 0) return;
    auto* v = static_cast<VecTriple*>(vec);
    auto* begin = gp<GtAdhocParam>(v->begin);
    auto* end = gp<GtAdhocParam>(v->end);
    auto* at = static_cast<GtAdhocParam*>(pos);
    size_t idx = static_cast<size_t>(at - begin);
    vec_reserve(vec, sizeof(GtAdhocParam), idx + n, n, true);
    begin = gp<GtAdhocParam>(v->begin);
    end = gp<GtAdhocParam>(v->end);
    at = begin + idx;
    std::memmove(at + n, at, static_cast<size_t>(reinterpret_cast<char*>(end) - reinterpret_cast<char*>(at)));
    const auto* src = static_cast<const GtAdhocParam*>(value);
    for (u32 i = 0; i < n; ++i) param_copy(&at[i], src);
    v->end = gslot(reinterpret_cast<char*>(end) + static_cast<size_t>(n) * sizeof(GtAdhocParam));
}

void gt_vector_erase(void* vec, void* first, void* last) {
    auto* v = static_cast<VecTriple*>(vec);
    auto* a = static_cast<char*>(first);
    auto* b = static_cast<char*>(last);
    auto* end = gp<char>(v->end);
    size_t n = static_cast<size_t>(b - a);
    if (n > 0) {
        std::memmove(a, b, static_cast<size_t>(end - b));
        v->end = gslot(end - n);
    }
}

void* gt_vector_copy_range(void* first, void* last, void* dst, void*) {
    auto* src = static_cast<const GtAdhocParam*>(first);
    auto* end = static_cast<const GtAdhocParam*>(last);
    auto* out = static_cast<GtAdhocParam*>(dst);
    size_t n = static_cast<size_t>(end - src);
    for (size_t i = 0; i < n; ++i) param_copy(&out[i], &src[i]);
    return out + n;
}

void gt_tree_fini(void*, void*) {}

// ---- readable EBOOT data symbols used by the linked handlers -------------------
extern const char s_ADCH_004ae668[] = "ADCH";
extern const char s_HCode_004ae588[] = "HCode";
extern const char s_HCode_004ac2f0[] = "HCode";
extern const char s_HInst_004ac2a4[] = "HInst";
extern const char s_HInst_004ade08[] = "HInst";
extern const char s_HObject_004ac284[] = "HObject";
extern const char s_HValue_004ac28c[] = "HValue";
extern const char s_HModule_004ac2ac[] = "HModule";
extern const char s_HObject_004acb5c[] = "HObject";
extern const char s_HStringStream_004ae670[] = "HStringStream";
extern const char s_empty_0048bea4[] = "";
extern const char s__no_file__004ac2b4[] = "__no_file__";

// ---- control frame vtables -----------------------------------------------------
void ctrl_destroy(GtAdhocControlEntry* entry) { std::free(entry); }
u32 frame_kind(GtAdhocControlEntry*) { return 0; }
u32 scope_kind(GtAdhocControlEntry*) { return 1; }
u32 try_kind(GtAdhocControlEntry*) { return 2; }
void frame_unwind(GtAdhocControlEntry* base, GtAdhocThread* f) {
    auto* call = reinterpret_cast<GtAdhocCallFrame*>(base);
    f->scope = call->scope;
    f->code = call->code;
    f->pc = call->pc;
    f->stack = call->stack;
    f->base_pc = call->base_pc;
    f->line = call->line;
    if (f->call_depth > 0) f->call_depth -= 1;
}
void scope_unwind(GtAdhocControlEntry* base, GtAdhocThread* f) {
    auto* entry = reinterpret_cast<GtAdhocScopeEntry*>(base);
    f->scope = entry->saved_scope;
}
void try_unwind(GtAdhocControlEntry* base, GtAdhocThread* f) {
    auto* entry = reinterpret_cast<GtAdhocTryEntry*>(base);
    GtAdhocValueStack* stack = gp<GtAdhocValueStack>(f->stack);
    if (stack && stack->top > entry->saved_top) stack->top = entry->saved_top;
}
u32 ctrl_describe(GtAdhocControlEntry*, GtAdhocErrorInfo*) { return 0; }

const GtAdhocFrameEntryVtbl gt_frame_vtbl_004cf6c0 = {
    0, gfn_slot(ctrl_destroy), gfn_slot(frame_kind), gfn_slot(frame_unwind), gfn_slot(frame_unwind), gfn_slot(ctrl_describe)};
const GtAdhocFrameEntryVtbl gt_scope_vtbl_004cf6a0 = {
    0, gfn_slot(ctrl_destroy), gfn_slot(scope_kind), gfn_slot(scope_unwind), gfn_slot(scope_unwind), gfn_slot(ctrl_describe)};
const GtAdhocFrameEntryVtbl gt_try_vtbl_004cf660 = {
    0, gfn_slot(ctrl_destroy), gfn_slot(try_kind), gfn_slot(try_unwind), gfn_slot(try_unwind), gfn_slot(ctrl_describe)};

void gt_module_member_spec(u32* out_slot, void* param_raw,
                           u32* value_a, u32* value_b) {
    (void)param_raw;
    auto* slot = static_cast<LocalSlotObj*>(gt_alloc(sizeof(LocalSlotObj), 8));
    gt_hvalue_base_ctor(slot);
    slot->base.vtbl = gslot(&g_vt_local);
    slot->stored = nullptr;
    if (value_a != nullptr && *value_a != 0) {
        slot->stored = gp<GtAdhocObject>(*value_a);
        gt_obj_retain(slot->stored);
    } else if (value_b != nullptr && *value_b != 0) {
        slot->stored = gp<GtAdhocObject>(*value_b);
        gt_obj_retain(slot->stored);
    }
    GtAdhocObject* obj = reinterpret_cast<GtAdhocObject*>(slot);
    u32 tmp = gslot(obj);
    gt_holder_copy(out_slot, &tmp);
}

void gt_array_holder_new_empty(u32* out_slot) {
    auto* array = static_cast<GtAdhocArray*>(gt_alloc(0x30, 8));
    array->vtbl = gslot(readable_array_vtable());
    array->strong_refs = 0;
    array->weak_refs = 0;
    array->begin = 0;
    array->end = 0;
    array->cap = 0;
    GtAdhocObject* obj = reinterpret_cast<GtAdhocObject*>(array);
    u32 tmp = gslot(obj);
    gt_holder_copy(out_slot, &tmp);
}

void gt_array_holder_new(u32* out_slot, u32 count) {
    gt_array_holder_new_empty(out_slot);
    auto* array = gp<GtAdhocArray>(*out_slot);
    if (count > 0) {
        u32* items = static_cast<u32*>(std::calloc(count, sizeof(u32)));
        array->begin = gslot(items);
        array->end = gslot(items + count);
        array->cap = array->end;
    }
}
void gt_array_reserve_0041d9c4(void* vec_ptr, u32 count) {
    auto* v = static_cast<VecTriple*>(vec_ptr);
    u32* begin = gp<u32>(v->begin);
    u32* end = gp<u32>(v->end);
    u32* cap = gp<u32>(v->cap);
    size_t have = end && begin ? static_cast<size_t>(end - begin) : 0;
    size_t cap_count = cap && begin ? static_cast<size_t>(cap - begin) : 0;
    if (static_cast<size_t>(count) > cap_count) {
        u32* nb = static_cast<u32*>(std::calloc(count > 0 ? count : 1, sizeof(u32)));
        for (size_t i = 0; i < have; ++i) nb[i] = begin ? begin[i] : 0;
        std::free(begin);
        v->begin = gslot(nb);
        v->end = gslot(nb + have);
        v->cap = gslot(nb + count);
    }
}
void gt_hvalue_new_expr(u32* out_slot, u32* name_slot, u32* value_slot) {
    (void)name_slot;
    auto* obj = static_cast<ClosureObj*>(gt_alloc(sizeof(ClosureObj), 8));
    gt_hvalue_base_ctor(obj);
    obj->base.vtbl = gslot(&g_vt_generic);
    obj->code_obj = value_slot && *value_slot ? gp<GtAdhocObject>(*value_slot) : nullptr;
    if (obj->code_obj) gt_obj_retain(obj->code_obj);
    GtAdhocObject* o = reinterpret_cast<GtAdhocObject*>(obj);
    u32 tmp = gslot(o);
    gt_holder_copy(out_slot, &tmp);
}
void gt_function_object_ctor(GtAdhocObject* obj, u32* expr_slot) {
    auto* fn = reinterpret_cast<ClosureObj*>(obj);
    gt_hvalue_base_ctor(fn);
    fn->base.vtbl = gslot(&g_vt_closure);
    fn->code_obj = nullptr;
    if (expr_slot && *expr_slot) {
        auto* expr = reinterpret_cast<ClosureObj*>(gp<GtAdhocObject>(*expr_slot));
        fn->code_obj = expr->code_obj;
        if (fn->code_obj) gt_obj_retain(fn->code_obj);
    }
}
void gt_map_holder_new(u32* out_slot) {
    auto* map = static_cast<MapObj*>(gt_alloc(sizeof(MapObj), 8));
    map->base.vtbl = gslot(readable_map_vtable_slot());
    map->base.strong_refs = 0;
    map->base.weak_refs = 0;
    map->count = 0;
    GtAdhocObject* obj = reinterpret_cast<GtAdhocObject*>(map);
    u32 tmp = gslot(obj);
    gt_holder_copy(out_slot, &tmp);
}
static std::string readable_object_text(GtAdhocObject* obj) {
    if (!obj) return {};
    if (vtblp(obj) ==&g_vt_hstring || vtblp(obj) ==&gt_value_vtable_004b2b88) {
        auto* sv = reinterpret_cast<GtAdhocSymbolObject*>(obj);
        GtAdhocSymbol* sym = gp<GtAdhocSymbol>(sv->symbol);
        GtAdhocString* text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
        if (text) return std::string(reinterpret_cast<const char*>(text), GT_STRING_LEN(text));
    }
    if (vtblp(obj) ==&gt_value_int_vtable_004b4578) return std::to_string(reinterpret_cast<GtAdhocValue*>(obj)->value_14);
    return {};
}
static double readable_double_from_bits(GtAdhocObject* o) {
    auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
    u64 bits = (static_cast<u64>(lv->hi_1c) << 32) | lv->lo_18;
    double d = 0.0;
    std::memcpy(&d, &bits, sizeof(d));
    return d;
}
static bool readable_numeric(GtAdhocObject* v, int* rank, double* dbl, s64* sint) {
    if (!v || !v->vtbl) return false;
    if (vtblp(v) ==&gt_value_bool_vtable_004b8c00) {
        s64 x = reinterpret_cast<GtAdhocBoolValue*>(v)->value_14 ? 1 : 0;
        if (rank) *rank = 0; if (dbl) *dbl = static_cast<double>(x); if (sint) *sint = x;
        return true;
    }
    if (vtblp(v) ==&gt_value_int_vtable_004b4578) {
        s64 x = static_cast<s32>(reinterpret_cast<GtAdhocValue*>(v)->value_14);
        if (rank) *rank = 0; if (dbl) *dbl = static_cast<double>(x); if (sint) *sint = x;
        return true;
    }
    if (vtblp(v) ==&gt_value_long_vtable_004b4688) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(v);
        s64 x = static_cast<s64>((static_cast<u64>(lv->hi_1c) << 32) | lv->lo_18);
        if (rank) *rank = 2; if (dbl) *dbl = static_cast<double>(x); if (sint) *sint = x;
        return true;
    }
    if (vtblp(v) ==&gt_value_float_vtable_004b7f20) {
        float f = reinterpret_cast<GtAdhocFloatValue*>(v)->value_14;
        if (rank) *rank = 4; if (dbl) *dbl = static_cast<double>(f); if (sint) *sint = static_cast<s64>(f);
        return true;
    }
    if (vtblp(v) ==&g_vt_double) {
        double d = readable_double_from_bits(v);
        if (rank) *rank = 5; if (dbl) *dbl = d; if (sint) *sint = static_cast<s64>(d);
        return true;
    }
    return false;
}
static bool readable_to_bool(GtAdhocObject* v) {
    if (!v) return false;
    if (vtblp(v) ==&gt_value_bool_vtable_004b8c00) return reinterpret_cast<GtAdhocBoolValue*>(v)->value_14 != 0;
    if (vtblp(v) ==&gt_value_int_vtable_004b4578) return reinterpret_cast<GtAdhocValue*>(v)->value_14 != 0;
    if (vtblp(v) ==&gt_value_float_vtable_004b7f20) return reinterpret_cast<GtAdhocFloatValue*>(v)->value_14 != 0.0f;
    if (vtblp(v) ==&g_vt_double) return readable_double_from_bits(v) != 0.0;
    if (vtblp(v) ==&gt_value_long_vtable_004b4688) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(v);
        return ((static_cast<u64>(lv->hi_1c) << 32) | lv->lo_18) != 0;
    }
    if (vtblp(v) ==&g_vt_hstring || vtblp(v) ==&gt_value_vtable_004b2b88) return !readable_object_text(v).empty();
    return true;
}
static std::string readable_scalar_text(GtAdhocObject* v) {
    if (!v) return "nil";
    if (vtblp(v) ==&gt_value_bool_vtable_004b8c00) return reinterpret_cast<GtAdhocBoolValue*>(v)->value_14 ? "true" : "false";
    if (vtblp(v) ==&gt_value_int_vtable_004b4578) return std::to_string(static_cast<s32>(reinterpret_cast<GtAdhocValue*>(v)->value_14));
    if (vtblp(v) ==&gt_value_float_vtable_004b7f20) return std::to_string(reinterpret_cast<GtAdhocFloatValue*>(v)->value_14);
    if (vtblp(v) ==&g_vt_double) return std::to_string(readable_double_from_bits(v));
    if (vtblp(v) ==&gt_value_long_vtable_004b4688) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(v);
        return std::to_string(static_cast<s64>((static_cast<u64>(lv->hi_1c) << 32) | lv->lo_18));
    }
    if (vtblp(v) ==&g_vt_hstring || vtblp(v) ==&gt_value_vtable_004b2b88) return readable_object_text(v);
    return {};
}
static bool readable_values_equal(GtAdhocObject* a, GtAdhocObject* b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    int ra = 0, rb = 0;
    double da = 0, db = 0;
    s64 ia = 0, ib = 0;
    if (readable_numeric(a, &ra, &da, &ia) && readable_numeric(b, &rb, &db, &ib)) {
        if (std::max(ra, rb) >= 4) return da == db;
        return ia == ib;
    }
    if ((vtblp(a) ==&g_vt_hstring || vtblp(a) ==&gt_value_vtable_004b2b88) &&
        (vtblp(b) ==&g_vt_hstring || vtblp(b) ==&gt_value_vtable_004b2b88)) {
        return readable_object_text(a) == readable_object_text(b);
    }
    return a == b;
}
u32 gt_operator_eval(u32* result_slot, u32* op_symbol, u32 argc, u32* args) {
    if (!result_slot || !op_symbol || !*op_symbol || !args || argc < 1) return 0;
    GtAdhocSymbol* sym = gp<GtAdhocSymbol>(*op_symbol);
    GtAdhocString* sym_text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
    std::string op = sym_text ? std::string(reinterpret_cast<const char*>(sym_text), GT_STRING_LEN(sym_text)) : std::string();
    GtAdhocObject* a = gp<GtAdhocObject>(args[0]);
    if (argc == 1) {
        if (!a) return 0;
        if (op == "__not__") { gt_value_new_bool(result_slot, readable_to_bool(a) ? 0 : 1); return 1; }
        if (op == "__uminus__") {
            if (vtblp(a) ==&gt_value_float_vtable_004b7f20) {
                float f = -reinterpret_cast<GtAdhocFloatValue*>(a)->value_14;
                auto* obj = static_cast<GtAdhocFloatValue*>(gt_alloc(sizeof(GtAdhocFloatValue), 4));
                gt_hvalue_base_ctor(obj);
                obj->value_14 = f;
                obj->base.vtbl = gslot(&gt_value_float_vtable_004b7f20);
                GtAdhocObject* out = reinterpret_cast<GtAdhocObject*>(obj);
                gt_holder_copy(result_slot, &out);
                return 1;
            }
            if (vtblp(a) ==&g_vt_double) {
                auto* lv = reinterpret_cast<GtAdhocLongValue*>(a);
                uint64_t bits = ((uint64_t)lv->hi_1c << 32) | lv->lo_18;
                double d = 0.0;
                std::memcpy(&d, &bits, sizeof(d));
                d = -d;
                std::memcpy(&bits, &d, sizeof(bits));
                gt_value_new_double(result_slot, nullptr, (u32)bits, (u32)(bits >> 32));
                return 1;
            }
            if (vtblp(a) ==&gt_value_long_vtable_004b4688) {
                auto* lv = reinterpret_cast<GtAdhocLongValue*>(a);
                uint64_t bits = ((uint64_t)lv->hi_1c << 32) | lv->lo_18;
                bits = (uint64_t)(0ull - bits);
                gt_value_new_long(result_slot, (u64)bits);
                return 1;
            }
            s32 av = 0;
            if (a && vtblp(a) ==&gt_value_int_vtable_004b4578) av = static_cast<s32>(reinterpret_cast<GtAdhocValue*>(a)->value_14);
            else if (a && vtblp(a) ==&gt_value_bool_vtable_004b8c00) av = reinterpret_cast<GtAdhocBoolValue*>(a)->value_14 ? 1 : 0;
            gt_value_new_int(result_slot, static_cast<u32>(-av));
            return 1;
        }
        if (op == "__invert__") {
            s32 av = 0;
            if (a && vtblp(a) ==&gt_value_int_vtable_004b4578) av = static_cast<s32>(reinterpret_cast<GtAdhocValue*>(a)->value_14);
            gt_value_new_int(result_slot, static_cast<u32>(~av));
            return 1;
        }
        return 0;
    }
    if (argc < 2) return 0;
    GtAdhocObject* b = gp<GtAdhocObject>(args[1]);
    if (op == "__eq__" || op == "__ne__") {
        bool eq = readable_values_equal(a, b);
        gt_value_new_bool(result_slot, (op == "__eq__") ? (eq ? 1 : 0) : (eq ? 0 : 1));
        return 1;
    }
    if (!a || !b) return 0;
    int ra = 0, rb = 0;
    double da = 0, db = 0;
    s64 ia = 0, ib = 0;
    if (readable_numeric(a, &ra, &da, &ia) && readable_numeric(b, &rb, &db, &ib)) {
        const int rank = std::max(ra, rb);
        if (rank >= 4) {
            double r = 0.0;
            bool is_bool = false;
            if (op == "+" || op == "__add__") r = da + db;
            else if (op == "-" || op == "__sub__") r = da - db;
            else if (op == "*" || op == "__mul__") r = da * db;
            else if (op == "/" || op == "__div__") r = da / db;
            else if (op == "%" || op == "__mod__") r = std::fmod(da, db);
            else if (op == "**" || op == "__pow__") r = std::pow(da, db);
            else if (op == "==" || op == "__eq__") { r = da == db; is_bool = true; }
            else if (op == "!=" || op == "__ne__") { r = da != db; is_bool = true; }
            else if (op == "<" || op == "__lt__") { r = da < db; is_bool = true; }
            else if (op == "<=" || op == "__le__") { r = da <= db; is_bool = true; }
            else if (op == ">" || op == "__gt__") { r = da > db; is_bool = true; }
            else if (op == ">=" || op == "__ge__") { r = da >= db; is_bool = true; }
            else return 0;
            if (is_bool) gt_value_new_bool(result_slot, r ? 1 : 0);
            else if (rank == 4) gt_value_new_float_bits(result_slot, static_cast<float>(r));
            else {
                u64 bits = 0; std::memcpy(&bits, &r, sizeof(bits));
                gt_value_new_double(result_slot, nullptr, static_cast<u32>(bits), static_cast<u32>(bits >> 32));
            }
            return 1;
        }
        s64 r = 0;
        bool is_bool = false;
        if (op == "+" || op == "__add__") r = static_cast<s64>(static_cast<u64>(ia) + static_cast<u64>(ib));
        else if (op == "-" || op == "__sub__") r = static_cast<s64>(static_cast<u64>(ia) - static_cast<u64>(ib));
        else if (op == "*" || op == "__mul__") r = static_cast<s64>(static_cast<u64>(ia) * static_cast<u64>(ib));
        else if (op == "/" || op == "__div__") {
            if (ib == 0) { readable_raise("DIV_ZERO", "division by zero", -1, -1, ""); return 0; }
            r = (ia == static_cast<s64>(0x8000000000000000ull) && ib == -1) ? ia : ia / ib;
        }
        else if (op == "%" || op == "__mod__") {
            if (ib == 0) { readable_raise("DIV_ZERO", "modulo by zero", -1, -1, ""); return 0; }
            r = (ia == static_cast<s64>(0x8000000000000000ull) && ib == -1) ? 0 : ia % ib;
        }
        else if (op == "&" || op == "__and__") r = ia & ib;
        else if (op == "|" || op == "__or__") r = ia | ib;
        else if (op == "^" || op == "__xor__") r = ia ^ ib;
        else if (op == "<<" || op == "__lshift__") r = static_cast<s64>(static_cast<u64>(ia) << (static_cast<u64>(ib) & 63));
        else if (op == ">>" || op == "__rshift__") r = ia >> (static_cast<u64>(ib) & 63);
        else if (op == "==" || op == "__eq__") { r = ia == ib; is_bool = true; }
        else if (op == "!=" || op == "__ne__") { r = ia != ib; is_bool = true; }
        else if (op == "<" || op == "__lt__") { r = ia < ib; is_bool = true; }
        else if (op == "<=" || op == "__le__") { r = ia <= ib; is_bool = true; }
        else if (op == ">" || op == "__gt__") { r = ia > ib; is_bool = true; }
        else if (op == ">=" || op == "__ge__") { r = ia >= ib; is_bool = true; }
        else return 0;
        if (is_bool) gt_value_new_bool(result_slot, r ? 1 : 0);
        else if (rank == 2) gt_value_new_long(result_slot, static_cast<u64>(r));
        else gt_value_new_int(result_slot, static_cast<u32>(static_cast<s32>(r)));
        return 1;
    }
    const bool a_str = a && (vtblp(a) ==&g_vt_hstring || vtblp(a) ==&gt_value_vtable_004b2b88);
    const bool b_str = b && (vtblp(b) ==&g_vt_hstring || vtblp(b) ==&gt_value_vtable_004b2b88);
    if (op == "__add__" && (a_str || b_str)) {
        std::string s = readable_scalar_text(a) + readable_scalar_text(b);
        GtAdhocString* tmp = nullptr;
        gt_string_from_cstr(&tmp, s.c_str(), nullptr);
        GtAdhocObject* symval = nullptr;
        gt_value_symbol_from_string(&symval, &tmp);
        if (tmp) str_release_slot_value(tmp);
        if (symval) { gt_holder_copy(result_slot, &symval); gt_holder_release(&symval); }
        return 1;
    }
    if ((op == "__lt__" || op == "__le__" || op == "__gt__" || op == "__ge__") && a_str && b_str) {
        std::string sa = readable_object_text(a), sb = readable_object_text(b);
        bool r = op == "__lt__" ? sa < sb : op == "__le__" ? sa <= sb : op == "__gt__" ? sa > sb : sa >= sb;
        gt_value_new_bool(result_slot, r ? 1 : 0);
        return 1;
    }
    // EBOOT gt_operator_eval 0x27458c returns 0 when no handler matches (including
    // nil operands for non-eq/ne operators); the operator handler pushes an empty
    // (nil) result and execution continues.
    return 0;
}

// ---- holders / object refcounting ---------------------------------------------
void gt_hany_ctor(void* obj) {
    auto* o = static_cast<GtAdhocObject*>(obj);
    o->vtbl = 0;
    o->strong_refs = 0;
    o->weak_refs = 0;
    o->field_0c = 0;
    o->field_10 = 0;
}

void gt_hvalue_base_ctor(void* obj) { gt_hany_ctor(obj); }

void gt_hcode_base_ctor2(void* obj, void*) { gt_hany_ctor(obj); }

void gt_obj_retain_weak(void* object) {
    if (object == nullptr) return;
    auto* o = static_cast<GtAdhocObject*>(object);
    o->weak_refs += 1;
}

void gt_obj_retain(void* object) {
    if (object == nullptr) return;
    auto* o = static_cast<GtAdhocObject*>(object);
    u32 old = o->strong_refs;
    o->strong_refs = old + 1;
    if (old == 0) gt_obj_retain_weak(object);
}

void gt_obj_release_weak(void* object) {
    if (object == nullptr) return;
    auto* o = static_cast<GtAdhocObject*>(object);
    u32 old = o->weak_refs;
    o->weak_refs = old - 1;
    if (old == 1 && vtblp(o) != nullptr && vtblp(o)->destroy != 0) {
        gfn<GtFn_GtAdhocValueVtbl_destroy>(vtblp(o)->destroy)(o);
    }
}

void gt_obj_release(void* object) {
    if (object == nullptr) return;
    auto* o = static_cast<GtAdhocObject*>(object);
    u32 old = o->strong_refs;
    o->strong_refs = old - 1;
    if (old == 1) {
        if (vtblp(o) != nullptr && vtblp(o)->dispose != 0) gfn<GtFn_GtAdhocValueVtbl_dispose>(vtblp(o)->dispose)(o);
        gt_obj_release_weak(object);
    }
}

void gt_holder_assign(void* dst_slot, void* object) {
    auto* obj = static_cast<GtAdhocObject*>(object);
    if (obj != nullptr) gt_obj_retain(obj);
    GtAdhocObject* old = pget<GtAdhocObject>(dst_slot);
    if (old != nullptr) gt_obj_release(old);
    pset(dst_slot, obj);
}

u32 gt_holder_release(void* slot) {
    GtAdhocObject* old = slot ? pget<GtAdhocObject>(slot) : nullptr;
    if (old != nullptr) gt_obj_release(old);
    return 0;
}

void gt_holder_init_empty(void* slot) {
    sset(slot, 0);
}

void gt_holder_init_nil_259438(u32* slot) {
    *slot = 0;
}

void gt_holder_copy(void* dst_slot, void* src_slot) {
    GtAdhocObject* o = src_slot ? pget<GtAdhocObject>(src_slot) : nullptr;
    if (o != nullptr) gt_obj_retain(o);
    pset(dst_slot, o);
}
void gt_holder_copy_thunk(void* dst, void* src) { gt_holder_copy(dst, src); }
u32 gt_holder_copy_thunk2(void* dst, void* src) { gt_holder_copy(dst, src); return 0; }
void gt_holder_copy_257ab8(void* dst, void* src) { gt_holder_copy(dst, src); }
void gt_holder_copy_272abc(void* dst, void* src) { gt_holder_copy(dst, src); }
void gt_holder_copy_2b1004(void* dst, void* src) { gt_holder_copy(dst, src); }
void gt_holder_copy_28c470(void* dst, void* src) { gt_holder_copy(dst, src); }
void gt_holder_copy_26de28(void* dst, void* src) { gt_holder_copy(dst, src); }
void gt_holder_copy_2780d8(void* dst, void* src) { gt_holder_copy(dst, src); }
void gt_holder_copy_0025dbd0(void* dst, void* src) { gt_holder_copy(dst, src); }
void gt_holder_copy_00259dbd0(void* dst, void* src) { gt_holder_copy(dst, src); }
void gt_holder_copy_00259414(void* dst, void* src) { gt_holder_copy(dst, src); }
void gt_holder_copy_257a78(void* dst, void* src) { gt_holder_copy(dst, src); }

void gt_value_nil(void* out_slot) {
    sset(out_slot, 0);
}

void gt_value_symbol_from_string(void* out_slot, void* str_slot) {
    GtAdhocString* text = str_slot ? pget<GtAdhocString>(str_slot) : gt_adhoc_empty_string;
    auto* obj = reinterpret_cast<GtAdhocSymbolObject*>(gt_alloc(sizeof(GtAdhocSymbolObject), 8));
    gt_hvalue_base_ctor(obj);
    obj->base.vtbl = gslot(&g_vt_hstring);
    GtAdhocSymbol* sym = intern_symbol(text ? reinterpret_cast<const char*>(text) : "",
                                text ? str_len(text) : 0);
    obj->symbol = gslot(sym);
    sym->refs += 1;
    GtAdhocObject* value = reinterpret_cast<GtAdhocObject*>(obj);
    gt_holder_copy(out_slot, &value);
}

void gt_value_new_void(u32* out_slot, u32* name_slot, u32 line) {
    auto* obj = static_cast<GtAdhocValue*>(gt_alloc(sizeof(GtAdhocValue), 8));
    gt_hvalue_base_ctor(obj);
    obj->base.vtbl = gslot(&g_vt_void);
    obj->value_14 = line;
    (void)name_slot;
    GtAdhocObject* objp = reinterpret_cast<GtAdhocObject*>(obj);
    gt_holder_copy(out_slot, &objp);
}
void gt_value_new_long(u32* out_slot, u64 value) {
    auto* obj = static_cast<GtAdhocLongValue*>(gt_alloc(sizeof(GtAdhocLongValue), 8));
    gt_hvalue_base_ctor(obj);
    obj->lo_18 = static_cast<u32>(value);
    obj->hi_1c = static_cast<u32>(value >> 32);
    obj->base.vtbl = gslot(&gt_value_long_vtable_004b4688);
    GtAdhocObject* objp = reinterpret_cast<GtAdhocObject*>(obj);
    gt_holder_copy(out_slot, &objp);
}
void gt_value_new_double(u32* out_slot, GtAdhocThread* f, u32 lo, u32 hi) {
    (void)f;
    auto* obj = static_cast<GtAdhocLongValue*>(gt_alloc(sizeof(GtAdhocLongValue), 8));
    gt_hvalue_base_ctor(obj);
    obj->lo_18 = lo;
    obj->hi_1c = hi;
    obj->base.vtbl = gslot(&g_vt_double);
    GtAdhocObject* objp = reinterpret_cast<GtAdhocObject*>(obj);
    gt_holder_copy(out_slot, &objp);
}
void gt_value_new_uint(u32* out_slot, u32 value) {
    auto* obj = static_cast<GtAdhocValue*>(gt_alloc(sizeof(GtAdhocValue), 8));
    gt_hvalue_base_ctor(obj);
    obj->base.vtbl = gslot(&gt_value_int_vtable_004b4578);
    obj->value_14 = value;
    GtAdhocObject* objp = reinterpret_cast<GtAdhocObject*>(obj);
    gt_holder_copy(out_slot, &objp);
}
u32* gt_symvec_ref(u32* out, GtAdhocSymbolVec* vec, u32 index) {
    if (out != nullptr) {
        u32* begin = vec ? gp<u32>(vec->begin) : nullptr;
        u32* end = vec ? gp<u32>(vec->end) : nullptr;
        GtAdhocSymbol* sym = (begin && begin + index < end) ? gp<GtAdhocSymbol>(begin[index]) : nullptr;
        if (sym) sym->refs += 1;
        pset(out, sym);
    }
    return out;
}
u32* gt_symvec_last_ref(u32* out, GtAdhocSymbolVec* vec) {
    if (out != nullptr) {
        GtAdhocSymbol* sym = nullptr;
        u32* begin = vec ? gp<u32>(vec->begin) : nullptr;
        u32* end = vec ? gp<u32>(vec->end) : nullptr;
        if (begin && end > begin) sym = gp<GtAdhocSymbol>(end[-1]);
        if (sym) sym->refs += 1;
        pset(out, sym);
    }
    return out;
}
s32 gt_symvec_count(GtAdhocSymbolVec* vec) {
    u32* begin = vec ? gp<u32>(vec->begin) : nullptr;
    u32* end = vec ? gp<u32>(vec->end) : nullptr;
    return (begin && end) ? static_cast<s32>(end - begin) : 0;
}
u32 gt_holder_check_assign(u32* out_slot, u32* src_slot) {
    if (src_slot && *src_slot) {
        gt_holder_assign(out_slot, gp<GtAdhocObject>(*src_slot));
        return 1;
    }
    return 0;
}
static const char* readable_last_symbol_text(GtAdhocSymbolVec* names) {
    u32* begin = names ? gp<u32>(names->begin) : nullptr;
    u32* end = names ? gp<u32>(names->end) : nullptr;
    if (!begin || !end || end <= begin) return nullptr;
    GtAdhocSymbol* sym = gp<GtAdhocSymbol>(end[-1]);
    GtAdhocString* text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
    if (!text) return nullptr;
    return reinterpret_cast<const char*>(text);
}
static bool readable_is_builtin_native(const char* name) {
    if (!name) return false;
    return std::strcmp(name, "bench_error") == 0 || std::strcmp(name, "bench_native") == 0 ||
           std::strcmp(name, "gtts_events_on") == 0 || std::strcmp(name, "gtts_events_emit") == 0 ||
           std::strcmp(name, "gtts_cars_current") == 0 || std::strcmp(name, "gtts_ui_hud_text") == 0 ||
           std::strcmp(name, "gtts_gameplay_lap") == 0;
}
u32* gt_hmodule_find_member(u32* out_slot, GtAdhocObject* scope,
                                       u32* temp_slot, GtAdhocSymbolVec* names) {
    (void)scope;
    if (std::getenv("GT_READABLE_DEBUG")) std::fprintf(stderr, "DBG find_member scope=%p temp=%p names=%p\n", (void*)scope, (void*)temp_slot, (void*)names);
    if (out_slot) *out_slot = 0;
    const char* text = readable_last_symbol_text(names);
    if (std::getenv("GT_READABLE_DEBUG")) std::fprintf(stderr, "DBG find_member text=%s\n", text ? text : "(null)");
    if (temp_slot && !*temp_slot && text) {
        GtAdhocObject* recv = readable_current_receiver();
        if (recv && vtblp(recv) ==instance_vtable()) {
            GtAdhocObject* bound = nullptr;
            if (std::strncmp(text, "__super__::", 11) == 0) {
                bound = readable_make_super_method(recv, text + 11);
            } else if (std::strstr(text, "::") == nullptr) {
                bound = readable_make_bound_method(recv, text);
            }
            if (bound) {
                gt_holder_assign(temp_slot, bound);
                return out_slot;
            }
        }
        GtAdhocObject* mod = readable_find_module(text);
        GtAdhocObject* cls = readable_find_or_make_class(text);
        if (mod) {
            gt_holder_assign(temp_slot, mod);
        } else if (cls) {
            gt_holder_assign(temp_slot, cls);
        } else if (readable_is_builtin_native(text)) {
            GtAdhocObject* fn = readable_make_native_fn(text);
            if (fn) gt_holder_assign(temp_slot, fn);
        }
        // Missing names return nil here, matching EBOOT's hmodule lookup. The
        // accessor created below carries the deferred assert/fault instead.
    }
    return out_slot;
}
void gt_attribute_accessor_new(u32* out_slot, u32* name_slot,
                               u32* object_slot, u32* accessor_slot) {
    (void)name_slot; (void)object_slot;
    if (!out_slot) return;
    GtAdhocObject* v = accessor_slot ? gp<GtAdhocObject>(*accessor_slot) : nullptr;
    if (!v) {
        auto* target = static_cast<AssertTargetObj*>(gt_alloc(sizeof(AssertTargetObj), 8));
        gt_hvalue_base_ctor(target);
        target->base.vtbl = gslot(&g_vt_assert_target);
        v = reinterpret_cast<GtAdhocObject*>(target);
    }
    gt_holder_assign(out_slot, v);
}
void gt_find_method(GtAdhocObject* obj, u32* out, GtAdhocSymbolVec* names) {
    if (!obj || !out) return;
    const char* key = readable_last_symbol_text(names);
    if (vtblp(obj) ==readable_map_vtable_slot()) {
        GtAdhocObject* attr = readable_make_map_attr(reinterpret_cast<MapObj*>(obj), key ? key : "");
        if (attr) gt_holder_assign(out, attr);
        return;
    }
    if (vtblp(obj) ==module_vtable()) {
        const char* mkey = key ? key : "";
        if (std::strcmp(mkey, "load") == 0 || std::strcmp(mkey, "clearStatic") == 0 ||
            std::strcmp(mkey, "defined") == 0 || std::strcmp(mkey, "defineStatic") == 0) {
            GtAdhocObject* builtin = readable_make_builtin(mkey, obj);
            if (builtin) gt_holder_assign(out, builtin);
            return;
        }
        GtAdhocObject* stored = nullptr;
        if (readable_find_scope_attribute(obj, key ? key : "", &stored)) {
            GtAdhocObject* attr = readable_make_value_attr(key ? key : "", stored);
            if (attr) gt_holder_assign(out, attr);
            return;
        }
        GtAdhocObject* attr = readable_make_module_attr(key ? key : "");
        if (attr) gt_holder_assign(out, attr);
        return;
    }
    if (vtblp(obj) ==class_vtable() || vtblp(obj) ==instance_vtable()) {
        GtAdhocObject* stored = nullptr;
        if (readable_find_scope_attribute(obj, key ? key : "", &stored)) {
            GtAdhocObject* attr = readable_make_value_attr(key ? key : "", stored);
            if (attr) gt_holder_assign(out, attr);
            return;
        }
    }
    if (readable_is_builtin_native(key) && obj == nullptr) {
        GtAdhocObject* fn = readable_make_native_fn(key);
        if (fn) gt_holder_assign(out, fn);
        return;
    }
    if (vtblp(obj) ==&g_vt_hstring || vtblp(obj) ==&gt_value_vtable_004b2b88) {
        GtAdhocObject* builtin = readable_make_builtin(key ? key : "", obj);
        if (builtin) gt_holder_assign(out, builtin);
        return;
    }
    GtAdhocObject* method = readable_make_bound_method(obj, key ? key : "");
    if (method) gt_holder_assign(out, method);
    if (vtblp(obj) ==readable_array_vtable() || (obj->vtbl && vtblp(obj)->has_array)) {
        GtAdhocObject* builtin = readable_make_builtin(key ? key : "", obj);
        if (builtin) gt_holder_assign(out, builtin);
        return;
    }
    // Match gtts attr_get for non-map/scope/instance objects: unknown attributes
    // resolve to a builtin/attribute object rather than failing in the handler.
    if (vtblp(obj) !=class_vtable() && vtblp(obj) !=instance_vtable()) {
        GtAdhocObject* builtin = readable_make_builtin(key ? key : "", obj);
        if (builtin) gt_holder_assign(out, builtin);
    }
}

}  // extern "C"

// ---- value / object vtables ----------------------------------------------------
namespace {
struct VTableSpec {
    GtAdhocValueVtbl v{};
};

void vt_dispose_noop(GtAdhocObject*) {}
void vt_destroy_free(GtAdhocObject* o) { std::free(o); }
void vt_destroy_nop(GtAdhocObject*) {}

u32 vt_to_bool_always(GtAdhocObject*) { return 1; }
s32 vt_to_int_zero(GtAdhocObject*) { return 0; }
u64 vt_to_long_zero(GtAdhocObject*) { return 0; }
u64 vt_to_ulong_zero(GtAdhocObject*) { return 0; }
float vt_to_float_zero(GtAdhocObject*) { return 0.0f; }
void vt_to_string_empty(GtAdhocString** out, GtAdhocObject*) {
    if (out) *out = gt_adhoc_empty_string;
}
void vt_noop2(GtAdhocObject*, void*) {}
void vt_noop3(GtAdhocObject*, void*, void*) {}
void vt_noop_slot20(GtAdhocObject*) {}
void vt_self_assign_copy(GtAdhocObject* self, void* out_slot);
void vt_self_assign_from(GtAdhocObject* self, void* value_slot);
u32 vt_self_defined(GtAdhocObject*);

// Missing scalar/object member callbacks on the readable adapter vtables used to be
// null; bytecode that legally probes a primitive (is_defined_value), evaluates a
// scalar element (`a0[3]`), or assigns an attribute on a scalar then crashed with
// SIGSEGV instead of producing the EBOOT nil/empty behavior or a VM error. Give
// every vtable safe defaults; array/map/object-specific vtables override them.
void vt_safe_element_get_nil(void* out_slot, GtAdhocObject* self, void* index_slot) {
    (void)self; (void)index_slot;
    auto** out = static_cast<GtAdhocObject**>(out_slot);
    if (!out) return;
    if (*out) gt_obj_release(*out);
    *out = nullptr;
}
void vt_safe_array_get_nil(void* out_slot, GtAdhocObject* self, u32 index) {
    (void)self; (void)index;
    auto** out = static_cast<GtAdhocObject**>(out_slot);
    if (!out) return;
    if (*out) gt_obj_release(*out);
    *out = nullptr;
}
void vt_safe_array_set_noop(GtAdhocObject*, u32, void*) {}
void vt_safe_map_insert_noop(GtAdhocObject*, void*, void*) {}
void vt_safe_selector_noop(GtAdhocObject*, void*) {}
void vt_safe_find_member_noop(GtAdhocObject*, void*, void*) {}
void* vt_safe_lookup_method_null(GtAdhocObject*, void*, void*) { return nullptr; }
u32 vt_safe_defined_zero(GtAdhocObject*, void*) { return 0u; }
u32 vt_safe_has_array_zero(GtAdhocObject*) { return 0u; }
u32 vt_safe_array_count_zero(GtAdhocObject*) { return 0u; }

#define GTTS_READABLE_VT_KIND_ERRORS(tag, text) \
    void vt_assign_reject_##tag(GtAdhocObject*, void*) { \
        readable_raise("TYPE_ERROR", "attribute assignment on " text, -1, -1, ""); \
    } \
    void vt_call_reject_##tag(GtAdhocObject*, void*, u32, void*) { \
        readable_raise("NOT_CALLABLE", text " is not callable", -1, -1, ""); \
    }
GTTS_READABLE_VT_KIND_ERRORS(int, "int")
GTTS_READABLE_VT_KIND_ERRORS(bool, "bool")
GTTS_READABLE_VT_KIND_ERRORS(float, "float")
GTTS_READABLE_VT_KIND_ERRORS(long, "long")
GTTS_READABLE_VT_KIND_ERRORS(double, "double")
GTTS_READABLE_VT_KIND_ERRORS(string, "string")
GTTS_READABLE_VT_KIND_ERRORS(symbol, "symbol")
GTTS_READABLE_VT_KIND_ERRORS(void, "void")
GTTS_READABLE_VT_KIND_ERRORS(native, "native")
GTTS_READABLE_VT_KIND_ERRORS(array, "array")
GTTS_READABLE_VT_KIND_ERRORS(map, "map")
GTTS_READABLE_VT_KIND_ERRORS(closure, "closure")
GTTS_READABLE_VT_KIND_ERRORS(generic, "scalar")
#undef GTTS_READABLE_VT_KIND_ERRORS

u32 vt_int_bool(GtAdhocObject* o) { return reinterpret_cast<GtAdhocValue*>(o)->value_14 != 0; }
u32 vt_bool_bool(GtAdhocObject* o) { return reinterpret_cast<GtAdhocBoolValue*>(o)->value_14 != 0; }
s32 vt_bool_int(GtAdhocObject* o) { return reinterpret_cast<GtAdhocBoolValue*>(o)->value_14 != 0 ? 1 : 0; }
u64 vt_bool_long(GtAdhocObject* o) { return reinterpret_cast<GtAdhocBoolValue*>(o)->value_14 != 0 ? 1 : 0; }
s32 vt_int_int(GtAdhocObject* o) { return static_cast<s32>(reinterpret_cast<GtAdhocValue*>(o)->value_14); }
u64 vt_int_long(GtAdhocObject* o) { return static_cast<u64>(static_cast<s64>(static_cast<s32>(reinterpret_cast<GtAdhocValue*>(o)->value_14))); }
u64 vt_int_ulong(GtAdhocObject* o) { return static_cast<u64>(static_cast<s64>(static_cast<s32>(reinterpret_cast<GtAdhocValue*>(o)->value_14))); }
float vt_int_float(GtAdhocObject* o) { return static_cast<float>(static_cast<s32>(reinterpret_cast<GtAdhocValue*>(o)->value_14)); }
void vt_to_operator_value_copy(void* out_slot, GtAdhocObject* self) {
    auto** out = static_cast<GtAdhocObject**>(out_slot);
    if (!out) return;
    gt_obj_retain(self);
    if (*out) gt_obj_release(*out);
    *out = self;
}
void vt_int_string(GtAdhocString** out, GtAdhocObject* o) {
    if (!out) return;
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d", static_cast<int>(vt_int_int(o)));
    GtAdhocString* tmp = nullptr;
    gt_string_from_cstr(&tmp, buf, nullptr);
    *out = tmp;
}

void vt_to_operator_value_copy(void* out_slot, GtAdhocObject* self);
GtAdhocValueVtbl make_vtbl(const char* kind) {
    GtAdhocValueVtbl v{};
    v.destroy = gfn_slot(vt_destroy_free);
    v.dispose = gfn_slot(vt_dispose_noop);
    v.to_bool = gfn_slot(vt_to_bool_always);
    v.to_int = gfn_slot(vt_to_int_zero);
    v.to_long = gfn_slot(vt_to_long_zero);
    v.to_ulong = gfn_slot(vt_to_ulong_zero);
    v.to_float = gfn_slot(vt_to_float_zero);
    v.to_string = gfn_slot(vt_to_string_empty);
    v.to_operator_value = gfn_slot(vt_to_operator_value_copy);
    v.assign_copy = gfn_slot(vt_self_assign_copy);
    v.assign_from = gfn_slot(vt_self_assign_from);
    v.is_defined_value = gfn_slot(vt_self_defined);
    v.element_get = gfn_slot(vt_safe_element_get_nil);
    v.array_get = gfn_slot(vt_safe_array_get_nil);
    v.array_set = gfn_slot(vt_safe_array_set_noop);
    v.map_insert = gfn_slot(vt_safe_map_insert_noop);
    v.has_array = gfn_slot(vt_safe_has_array_zero);
    v.array_count = gfn_slot(vt_safe_array_count_zero);
    v.defined = gfn_slot(vt_safe_defined_zero);
    v.lookup_method = gfn_slot(vt_safe_lookup_method_null);
    v.find_member = gfn_slot(vt_safe_find_member_noop);
    v.selector = gfn_slot(vt_safe_selector_noop);
    v.value_1c = gfn_slot(vt_noop3);
    v.slot_20 = gfn_slot(vt_noop_slot20);
    if (kind == std::string("int")) {
        v.assign_from = gfn_slot(vt_assign_reject_int);
        v.call = gfn_slot(vt_call_reject_int);
    } else if (kind == std::string("bool")) {
        v.assign_from = gfn_slot(vt_assign_reject_bool);
        v.call = gfn_slot(vt_call_reject_bool);
    } else if (kind == std::string("float")) {
        v.assign_from = gfn_slot(vt_assign_reject_float);
        v.call = gfn_slot(vt_call_reject_float);
    } else if (kind == std::string("long")) {
        v.assign_from = gfn_slot(vt_assign_reject_long);
        v.call = gfn_slot(vt_call_reject_long);
    } else if (kind == std::string("double")) {
        v.assign_from = gfn_slot(vt_assign_reject_double);
        v.call = gfn_slot(vt_call_reject_double);
    } else if (kind == std::string("string")) {
        v.assign_from = gfn_slot(vt_assign_reject_string);
        v.call = gfn_slot(vt_call_reject_string);
    } else if (kind == std::string("symbol")) {
        v.assign_from = gfn_slot(vt_assign_reject_symbol);
        v.call = gfn_slot(vt_call_reject_symbol);
    } else if (kind == std::string("void")) {
        v.assign_from = gfn_slot(vt_assign_reject_void);
        v.call = gfn_slot(vt_call_reject_void);
    } else if (kind == std::string("native")) {
        v.assign_from = gfn_slot(vt_assign_reject_native);
        v.call = gfn_slot(vt_call_reject_native);
    } else if (kind == std::string("array")) {
        v.assign_from = gfn_slot(vt_assign_reject_array);
        v.call = gfn_slot(vt_call_reject_array);
    } else if (kind == std::string("map")) {
        v.assign_from = gfn_slot(vt_assign_reject_map);
        v.call = gfn_slot(vt_call_reject_map);
    } else if (kind == std::string("closure")) {
        v.assign_from = gfn_slot(vt_assign_reject_closure);
        v.call = gfn_slot(vt_call_reject_closure);
    } else {
        v.assign_from = gfn_slot(vt_assign_reject_generic);
        v.call = gfn_slot(vt_call_reject_generic);
    }
    if (kind == std::string("int")) {
        v.to_bool = gfn_slot(vt_int_bool);
        v.to_int = gfn_slot(vt_int_int);
        v.to_long = gfn_slot(vt_int_long);
        v.to_ulong = gfn_slot(vt_int_ulong);
        v.to_float = gfn_slot(vt_int_float);
        v.to_string = gfn_slot(vt_int_string);
    }
    if (kind == std::string("bool")) {
        v.to_bool = gfn_slot(vt_bool_bool);
        v.to_int = gfn_slot(vt_bool_int);
        v.to_long = gfn_slot(vt_bool_long);
        v.to_ulong = gfn_slot(vt_bool_long);
        v.to_float = gfn_slot(+[](GtAdhocObject* o) -> float { return reinterpret_cast<GtAdhocBoolValue*>(o)->value_14 ? 1.0f : 0.0f; });
    }
    if (kind == std::string("float")) {
        v.to_bool = gfn_slot(+[](GtAdhocObject* o) -> u32 { return reinterpret_cast<GtAdhocFloatValue*>(o)->value_14 != 0.0f; });
        v.to_int = gfn_slot(+[](GtAdhocObject* o) -> s32 { return static_cast<s32>(reinterpret_cast<GtAdhocFloatValue*>(o)->value_14); });
        v.to_long = gfn_slot(+[](GtAdhocObject* o) -> u64 { return static_cast<u64>(static_cast<s64>(reinterpret_cast<GtAdhocFloatValue*>(o)->value_14)); });
        v.to_ulong = gfn_slot(+[](GtAdhocObject* o) -> u64 { return static_cast<u64>(static_cast<s64>(reinterpret_cast<GtAdhocFloatValue*>(o)->value_14)); });
        v.to_float = gfn_slot(+[](GtAdhocObject* o) -> float { return reinterpret_cast<GtAdhocFloatValue*>(o)->value_14; });
    }
    if (kind == std::string("double")) {
        v.to_bool = gfn_slot(+[](GtAdhocObject* o) -> u32 { double d = readable_double_from_bits(o); return d != 0.0; });
        v.to_int = gfn_slot(+[](GtAdhocObject* o) -> s32 { return static_cast<s32>(readable_double_from_bits(o)); });
        v.to_long = gfn_slot(+[](GtAdhocObject* o) -> u64 { return static_cast<u64>(static_cast<s64>(readable_double_from_bits(o))); });
        v.to_ulong = gfn_slot(+[](GtAdhocObject* o) -> u64 { return static_cast<u64>(static_cast<s64>(readable_double_from_bits(o))); });
        v.to_float = gfn_slot(+[](GtAdhocObject* o) -> float { return static_cast<float>(readable_double_from_bits(o)); });
    }
    if (kind == std::string("long")) {
        v.to_bool = gfn_slot(+[](GtAdhocObject* o) -> u32 {
            auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
            return ((static_cast<u64>(lv->hi_1c) << 32) | lv->lo_18) != 0;
        });
        v.to_int = gfn_slot(+[](GtAdhocObject* o) -> s32 {
            auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
            return static_cast<s32>(static_cast<u64>(lv->lo_18));
        });
        v.to_long = gfn_slot(+[](GtAdhocObject* o) -> u64 {
            auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
            return (static_cast<u64>(lv->hi_1c) << 32) | lv->lo_18;
        });
        v.to_ulong = v.to_long;
        v.to_float = gfn_slot(+[](GtAdhocObject* o) -> float {
            auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
            return static_cast<float>(static_cast<s64>((static_cast<u64>(lv->hi_1c) << 32) | lv->lo_18));
        });
    }
    return v;
}

const GtAdhocValueVtbl g_vt_int = make_vtbl("int");
const GtAdhocValueVtbl g_vt_bool = make_vtbl("bool");
const GtAdhocValueVtbl g_vt_float = make_vtbl("float");
const GtAdhocValueVtbl g_vt_long = make_vtbl("long");
const GtAdhocValueVtbl g_vt_string = make_vtbl("string");
const GtAdhocValueVtbl g_vt_symbol = make_vtbl("symbol");
void vt_array_element_get(void* out_slot, GtAdhocObject* self, void* index_slot);
void vt_array_element_set(GtAdhocObject* self, void* index_out, void* value);
void vt_array_get(void* out_slot, GtAdhocObject* self, u32 index);
void vt_array_set(GtAdhocObject* self, u32 index, void* value);
void vt_map_insert(GtAdhocObject* self, void* key_slot, void* value_slot);
void vt_map_element_get(void* out_slot, GtAdhocObject* self, void* key_slot);
const GtAdhocValueVtbl g_vt_array = [] {
    GtAdhocValueVtbl v = make_vtbl("array");
    v.element_get = gfn_slot(vt_array_element_get);
    v.array_get = gfn_slot(vt_array_get);
    v.array_set = gfn_slot(vt_array_set);
    v.has_array = gfn_slot(+[](GtAdhocObject*) -> u32 { return 1; });
    v.array_count = gfn_slot(+[](GtAdhocObject* self) -> u32 {
        auto* a = reinterpret_cast<GtAdhocArray*>(self);
        u32* begin = gp<u32>(a->begin);
        u32* end = gp<u32>(a->end);
        return begin && end ? (u32)(end - begin) : 0;
    });
    return v;
}();
const GtAdhocValueVtbl g_vt_map = [] {
    GtAdhocValueVtbl v = make_vtbl("map");
    v.map_insert = gfn_slot(vt_map_insert);
    v.element_get = gfn_slot(vt_map_element_get);
    return v;
}();
void vt_closure_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv);
const GtAdhocValueVtbl g_vt_closure = [] {
    GtAdhocValueVtbl v = make_vtbl("closure");
    v.call = gfn_slot(vt_closure_call);
    return v;
}();
const GtAdhocValueVtbl g_vt_hstring = make_vtbl("string");
const GtAdhocValueVtbl g_vt_void = make_vtbl("void");
void vt_local_assign_copy(GtAdhocObject* self, void* out_slot);
void vt_local_assign_from(GtAdhocObject* self, void* slots);
u32 vt_local_is_defined(GtAdhocObject* self);
const GtAdhocValueVtbl g_vt_local = [] {
    GtAdhocValueVtbl v = make_vtbl("local");
    v.assign_copy = gfn_slot(vt_local_assign_copy);
    v.assign_from = gfn_slot(vt_local_assign_from);
    v.is_defined_value = gfn_slot(vt_local_is_defined);
    return v;
}();
const GtAdhocValueVtbl g_vt_assert_target = [] {
    // EBOOT VARIABLE_EVAL/VARIABLE_PUSH creates an attribute accessor around an
    // unresolved member; using it (assign_copy for read, assign_from for
    // ASSIGN_POP) reaches the release assert stub HValue and then faults.
    GtAdhocValueVtbl v = make_vtbl("assert-target");
    v.assign_copy = gfn_slot(vt_assert_target_assign_copy);
    v.assign_from = gfn_slot(vt_assert_target_assign_from);
    v.is_defined_value = gfn_slot(vt_assert_target_is_defined);
    return v;
}();
const GtAdhocValueVtbl g_vt_double = make_vtbl("double");
const GtAdhocValueVtbl g_vt_generic = make_vtbl("generic");
struct ModuleObj {
    GtAdhocObject base;
    char name[64];
    std::unordered_map<std::string, GtAdhocObject*>* attributes;
    std::unordered_map<std::string, GtAdhocCode*>* methods;
};
std::unordered_map<std::string, ModuleObj*>* readable_module_map() {
    static auto* m = new std::unordered_map<std::string, ModuleObj*>();
    return m;
}
GtAdhocValueVtbl g_vt_module;
const GtAdhocValueVtbl* module_vtable();
std::unordered_map<std::string, GtAdhocObject*>* readable_global_var_map() {
    static auto* m = new std::unordered_map<std::string, GtAdhocObject*>();
    return m;
}
GtAdhocObject* readable_global_var(const char* name) {
    if (!name || !*name) return nullptr;
    auto& map = *readable_global_var_map();
    auto it = map.find(name);
    if (it != map.end()) return it->second;
    u32 spec_slot = 0, a = 0, b = 0;
    gt_module_member_spec(&spec_slot, nullptr, &a, &b);
    GtAdhocObject* spec = gp<GtAdhocObject>(spec_slot);
    if (!spec) return nullptr;
    map[name] = spec;
    return spec;
}
void readable_clear_global_vars() {
    readable_global_var_map()->clear();
    readable_module_map()->clear();
}
struct ClassObj {
    GtAdhocObject base;
    char name[64];
};
struct InstanceObj {
    GtAdhocObject base;
    char class_name[64];
    std::unordered_map<std::string, GtAdhocObject*>* attributes;
};
struct BoundMethodObj {
    GtAdhocObject base;
    GtAdhocCode* code;
    GtAdhocObject* instance;
};
struct ClassMethods {
    std::unordered_map<std::string, GtAdhocCode*> methods;
    std::vector<std::string> bases;
    std::unordered_map<std::string, GtAdhocObject*> attributes;
};
struct ReadableCallCtx {
    GtAdhocThread* thread;
    u32 depth;
    GtAdhocObject* receiver;
    bool ctor;
};
std::vector<ReadableCallCtx>* readable_call_ctxs() {
    static auto* v = new std::vector<ReadableCallCtx>();
    return v;
}
GtAdhocObject* readable_current_receiver() {
    auto* v = readable_call_ctxs();
    for (auto it = v->rbegin(); it != v->rend(); ++it) {
        if (!it->ctor && it->receiver) return it->receiver;
    }
    return nullptr;
}
std::unordered_map<std::string, ClassMethods>* readable_class_methods() {
    static std::unordered_map<std::string, ClassMethods>* m = new std::unordered_map<std::string, ClassMethods>();
    return m;
}
static void readable_store_attr_map(std::unordered_map<std::string, GtAdhocObject*>*& map,
                                    const std::string& name, GtAdhocObject* value) {
    if (!map) map = new std::unordered_map<std::string, GtAdhocObject*>();
    auto it = map->find(name);
    if (value) gt_obj_retain(value);
    if (it != map->end()) {
        if (it->second) gt_obj_release(it->second);
        it->second = value;
    } else {
        map->emplace(name, value);
    }
}
static void readable_store_attr_map_ref(std::unordered_map<std::string, GtAdhocObject*>& map,
                                        const std::string& name, GtAdhocObject* value) {
    auto it = map.find(name);
    if (value) gt_obj_retain(value);
    if (it != map.end()) {
        if (it->second) gt_obj_release(it->second);
        it->second = value;
    } else {
        map.emplace(name, value);
    }
}
void readable_define_scope_attribute(GtAdhocObject* scope, const char* name, GtAdhocObject* value) {
    if (!scope || !name || !*name) return;
    std::string key(name);
    if (vtblp(scope) ==module_vtable()) {
        auto* mod = reinterpret_cast<ModuleObj*>(scope);
        readable_store_attr_map(mod->attributes, key, value);
    } else if (vtblp(scope) ==class_vtable()) {
        auto* cls = reinterpret_cast<ClassObj*>(scope);
        auto& cm = (*readable_class_methods())[cls->name];
        readable_store_attr_map_ref(cm.attributes, key, value);
    } else if (vtblp(scope) ==instance_vtable()) {
        auto* inst = reinterpret_cast<InstanceObj*>(scope);
        readable_store_attr_map(inst->attributes, key, value);
    }
}
bool readable_find_scope_attribute(GtAdhocObject* scope, const char* name, GtAdhocObject** value_out) {
    if (!scope || !name || !*name) return false;
    std::string key(name);
    if (vtblp(scope) ==module_vtable()) {
        auto* mod = reinterpret_cast<ModuleObj*>(scope);
        if (!mod->attributes) return false;
        auto it = mod->attributes->find(key);
        if (it == mod->attributes->end()) return false;
        if (value_out) *value_out = it->second;
        return true;
    }
    if (vtblp(scope) ==instance_vtable()) {
        auto* inst = reinterpret_cast<InstanceObj*>(scope);
        if (inst->attributes) {
            auto it = inst->attributes->find(key);
            if (it != inst->attributes->end()) {
                if (value_out) *value_out = it->second;
                return true;
            }
        }
        auto& cmap = *readable_class_methods();
        auto cit = cmap.find(inst->class_name);
        if (cit == cmap.end()) return false;
        auto it = cit->second.attributes.find(key);
        if (it == cit->second.attributes.end()) return false;
        if (value_out) *value_out = it->second;
        return true;
    }
    if (vtblp(scope) ==class_vtable()) {
        auto* cls = reinterpret_cast<ClassObj*>(scope);
        auto& cmap = *readable_class_methods();
        auto cit = cmap.find(cls->name);
        if (cit == cmap.end()) return false;
        auto it = cit->second.attributes.find(key);
        if (it == cit->second.attributes.end()) return false;
        if (value_out) *value_out = it->second;
        return true;
    }
    return false;
}
GtAdhocObject* g_readable_current_class = nullptr;
GtAdhocValueVtbl g_vt_class;
GtAdhocValueVtbl g_vt_instance;
GtAdhocValueVtbl g_vt_bound;
void vt_class_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv);
void vt_bound_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv);
void vt_bound_value(GtAdhocObject* self, void* a, void* b);
const GtAdhocValueVtbl* class_vtable();
const GtAdhocValueVtbl* instance_vtable();
const GtAdhocValueVtbl* bound_vtable();
struct BuiltinObj {
    GtAdhocObject base;
    const char* name;
    GtAdhocObject* receiver;
};
GtAdhocValueVtbl g_vt_builtin;
const GtAdhocValueVtbl* builtin_vtable();
void vt_builtin_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv);
struct NativeFnObj {
    GtAdhocObject base;
    const char* name;
};
struct AttrObj {
    GtAdhocObject base;
    int kind;
    MapObj* map;
    GtAdhocObject* value;
    char key[64];
};
GtAdhocValueVtbl g_vt_native;
GtAdhocValueVtbl g_vt_attr;
void vt_native_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv);
void vt_attr_value(GtAdhocObject* self, void* a, void* b);
void vt_self_assign_copy(GtAdhocObject* self, void* out_slot) {
    if (!out_slot) return;
    gt_obj_retain(self);
    GtAdhocObject* old = pget<GtAdhocObject>(out_slot);
    if (old) gt_obj_release(old);
    pset(out_slot, self);
}
void vt_self_assign_from(GtAdhocObject* self, void* value_slot) {
    (void)self; (void)value_slot;
}
u32 vt_self_defined(GtAdhocObject*) { return 1u; }
const GtAdhocValueVtbl* native_vtable() {
    static bool init = false;
    if (!init) {
        g_vt_native = make_vtbl("native");
        g_vt_native.call = gfn_slot(vt_native_call);
        g_vt_native.assign_copy = gfn_slot(vt_self_assign_copy);
        g_vt_native.assign_from = gfn_slot(vt_self_assign_from);
        g_vt_native.is_defined_value = gfn_slot(vt_self_defined);
        g_vt_attr = make_vtbl("attr");
        g_vt_attr.value_1c = gfn_slot(vt_attr_value);
        g_vt_attr.assign_copy = gfn_slot(vt_self_assign_copy);
        g_vt_attr.assign_from = gfn_slot(vt_self_assign_from);
        g_vt_attr.is_defined_value = gfn_slot(vt_self_defined);
        init = true;
    }
    return &g_vt_native;
}
const GtAdhocValueVtbl* attr_vtable() {
    native_vtable();
    return &g_vt_attr;
}
const GtAdhocValueVtbl* class_vtable() {
    static bool init = false;
    if (!init) {
        g_vt_class = make_vtbl("class");
        g_vt_class.call = gfn_slot(vt_class_call);
        g_vt_class.assign_copy = gfn_slot(vt_self_assign_copy);
        g_vt_class.assign_from = gfn_slot(vt_self_assign_from);
        g_vt_class.is_defined_value = gfn_slot(vt_self_defined);
        g_vt_instance = make_vtbl("instance");
        g_vt_instance.assign_copy = gfn_slot(vt_self_assign_copy);
        g_vt_instance.assign_from = gfn_slot(vt_self_assign_from);
        g_vt_instance.is_defined_value = gfn_slot(vt_self_defined);
        g_vt_bound = make_vtbl("bound");
        g_vt_bound.call = gfn_slot(vt_bound_call);
        g_vt_bound.value_1c = gfn_slot(vt_bound_value);
        g_vt_bound.assign_copy = gfn_slot(vt_self_assign_copy);
        g_vt_bound.assign_from = gfn_slot(vt_self_assign_from);
        g_vt_bound.is_defined_value = gfn_slot(vt_self_defined);
        init = true;
    }
    return &g_vt_class;
}
const GtAdhocValueVtbl* instance_vtable() { class_vtable(); return &g_vt_instance; }
const GtAdhocValueVtbl* bound_vtable() { class_vtable(); return &g_vt_bound; }
void vt_class_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv) {
    GtAdhocObject* frame_obj = out_slot ? pget<GtAdhocObject>(out_slot) : nullptr;
    auto* th = reinterpret_cast<GtAdhocThread*>(frame_obj);
    if (!th) return;
    auto* cls = reinterpret_cast<ClassObj*>(self);
    auto* inst = static_cast<InstanceObj*>(gt_alloc(sizeof(InstanceObj) + kAllocHeadroom, 8));
    gt_hvalue_base_ctor(reinterpret_cast<GtAdhocObject*>(inst));
    inst->base.vtbl = gslot(instance_vtable());
    std::snprintf(inst->class_name, sizeof(inst->class_name), "%s", cls->name);
    GtAdhocObject* obj = reinterpret_cast<GtAdhocObject*>(inst);
    GtAdhocCode* init_code = nullptr;
    auto& map = *readable_class_methods();
    auto cit = map.find(cls->name);
    if (cit != map.end()) {
        for (const auto& kv : cit->second.attributes) {
            readable_store_attr_map(inst->attributes, kv.first, kv.second);
        }
        auto mit = cit->second.methods.find("__init__");
        if (mit != cit->second.methods.end()) init_code = mit->second;
    }
    if (init_code) {
        gt_obj_retain(obj);
        gt_obj_retain(obj);
        adhoc_call_code(th, reinterpret_cast<u32*>(&init_code), &th->result, static_cast<s32>(argc),
                        static_cast<u32*>(argv));
        GtAdhocCode* code = gp<GtAdhocCode>(th->code);
        GtAdhocInst* inst = code ? gp<GtAdhocInst>(code->inst) : nullptr;
        GtAdhocValueStack* stack = gp<GtAdhocValueStack>(th->stack);
        if (stack && code && inst) {
            u32* slot = gt_vstack_var_slot(stack, inst->field_0c);
            if (slot) gt_holder_assign(slot, obj);
        }
        auto* v = readable_call_ctxs();
        v->push_back(ReadableCallCtx{th, th->call_depth, obj, false});
        v->push_back(ReadableCallCtx{th, th->call_depth, obj, true});
        return;
    }
    adhoc_stack_push(th, &obj);
}
void vt_bound_value(GtAdhocObject* self, void* a, void* b) {
    (void)b;
    if (a) gt_holder_assign(a, self);
}
void vt_bound_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv) {
    auto* fn = reinterpret_cast<BoundMethodObj*>(self);
    GtAdhocObject* frame_obj = out_slot ? pget<GtAdhocObject>(out_slot) : nullptr;
    auto* th = reinterpret_cast<GtAdhocThread*>(frame_obj);
    if (!th || !fn || !fn->code) return;
    GtAdhocCode* code = fn->code;
    GtAdhocObject* receiver = fn->instance;
    if (receiver) gt_obj_retain(receiver);
    adhoc_call_code(th, reinterpret_cast<u32*>(&code), &th->result, static_cast<s32>(argc), static_cast<u32*>(argv));
    GtAdhocCode* cur_code = gp<GtAdhocCode>(th->code);
    GtAdhocInst* cur_inst = cur_code ? gp<GtAdhocInst>(cur_code->inst) : nullptr;
    GtAdhocValueStack* stack = gp<GtAdhocValueStack>(th->stack);
    if (receiver && stack && cur_code && cur_inst) {
        u32* slot = gt_vstack_var_slot(stack, cur_inst->field_0c);
        if (slot) gt_holder_assign(slot, receiver);
        auto* v = readable_call_ctxs();
        v->push_back(ReadableCallCtx{th, th->call_depth, receiver, false});
    }
}
const GtAdhocValueVtbl* module_vtable() {
    static bool init = false;
    if (!init) {
        g_vt_module = make_vtbl("module");
        g_vt_module.assign_copy = gfn_slot(vt_self_assign_copy);
        g_vt_module.assign_from = gfn_slot(vt_self_assign_from);
        g_vt_module.is_defined_value = gfn_slot(vt_self_defined);
        init = true;
    }
    return &g_vt_module;
}
GtAdhocObject* readable_find_module(const char* name) {
    if (!name || !*name) return nullptr;
    auto& map = *readable_module_map();
    auto it = map.find(name);
    return it == map.end() ? nullptr : reinterpret_cast<GtAdhocObject*>(it->second);
}
void readable_module_define_handler(GtAdhocInstr* instr, GtAdhocThread* f) {
    if (!instr) return;
    GtAdhocSymbolVec vec = gt_instr_symvec_get(instr, 0);
    u32* vb = gp<u32>(vec.begin);
    u32* ve = gp<u32>(vec.end);
    GtAdhocSymbol* sym = (vb && ve > vb) ? gp<GtAdhocSymbol>(ve[-1]) : nullptr;
    GtAdhocString* sym_text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
    std::string full = sym_text ? std::string(reinterpret_cast<const char*>(sym_text), GT_STRING_LEN(sym_text)) : std::string();
    std::string tail = full;
    const size_t pos = tail.rfind("::");
    if (pos != std::string::npos) tail = tail.substr(pos + 2);
    auto* mod = static_cast<ModuleObj*>(gt_alloc(sizeof(ModuleObj) + kAllocHeadroom, 8));
    gt_hvalue_base_ctor(reinterpret_cast<GtAdhocObject*>(mod));
    mod->base.vtbl = gslot(module_vtable());
    std::snprintf(mod->name, sizeof(mod->name), "%s", tail.c_str());
    auto& map = *readable_module_map();
    map[tail] = mod;
    if (!full.empty()) map[full] = mod;
    if (f) gt_frame_push_scope(f, reinterpret_cast<GtAdhocObject*>(mod));
}
void readable_require_handler(GtAdhocInstr* instr, GtAdhocThread* f) {
    (void)instr;
    std::string path;
    if (f && f->stack) {
        GtAdhocObject** slot = static_cast<GtAdhocObject**>(adhoc_stack_pop(f));
        if (slot && *slot) path = readable_object_text(*slot);
    }
    int pc = -1, line = -1;
    readable_last_instruction_context(0x1a, &pc, &line);
    readable_raise("MODULE_NOT_FOUND", "can't open module : " + path + " or relational modules", pc, line, "");
}
GtAdhocObject* readable_find_or_make_class(const char* name) {
    if (!name || !*name) return nullptr;
    auto& map = *readable_class_methods();
    auto it = map.find(name);
    if (it == map.end()) return nullptr;
    auto* cls = static_cast<ClassObj*>(gt_alloc(sizeof(ClassObj) + kAllocHeadroom, 8));
    gt_hvalue_base_ctor(reinterpret_cast<GtAdhocObject*>(cls));
    cls->base.vtbl = gslot(class_vtable());
    std::snprintf(cls->name, sizeof(cls->name), "%s", name);
    return reinterpret_cast<GtAdhocObject*>(cls);
}
GtAdhocCode* readable_find_class_method(const std::string& class_name, const char* key, int depth) {
    if (depth > 32) return nullptr;
    auto& map = *readable_class_methods();
    auto cit = map.find(class_name);
    if (cit == map.end()) return nullptr;
    auto mit = cit->second.methods.find(key);
    if (mit != cit->second.methods.end() && mit->second) return mit->second;
    for (const auto& base : cit->second.bases) {
        if (GtAdhocCode* code = readable_find_class_method(base, key, depth + 1)) return code;
    }
    return nullptr;
}
GtAdhocObject* readable_make_bound_method(GtAdhocObject* instance, const char* key) {
    if (!instance || vtblp(instance) !=instance_vtable() || !key || !*key) return nullptr;
    auto* inst = reinterpret_cast<InstanceObj*>(instance);
    GtAdhocCode* code = readable_find_class_method(inst->class_name, key, 0);
    if (!code) return nullptr;
    auto* bm = static_cast<BoundMethodObj*>(gt_alloc(sizeof(BoundMethodObj) + kAllocHeadroom, 8));
    gt_hvalue_base_ctor(reinterpret_cast<GtAdhocObject*>(bm));
    bm->base.vtbl = gslot(bound_vtable());
    bm->code = code;
    bm->instance = instance;
    return reinterpret_cast<GtAdhocObject*>(bm);
}
GtAdhocObject* readable_make_super_method(GtAdhocObject* instance, const char* key) {
    if (!instance || vtblp(instance) !=instance_vtable() || !key || !*key) return nullptr;
    auto* inst = reinterpret_cast<InstanceObj*>(instance);
    auto& map = *readable_class_methods();
    auto cit = map.find(inst->class_name);
    if (cit == map.end() || cit->second.bases.empty()) return nullptr;
    GtAdhocCode* code = readable_find_class_method(cit->second.bases.front(), key, 0);
    if (!code) return nullptr;
    auto* bm = static_cast<BoundMethodObj*>(gt_alloc(sizeof(BoundMethodObj) + kAllocHeadroom, 8));
    gt_hvalue_base_ctor(reinterpret_cast<GtAdhocObject*>(bm));
    bm->base.vtbl = gslot(bound_vtable());
    bm->code = code;
    bm->instance = instance;
    return reinterpret_cast<GtAdhocObject*>(bm);
}
void readable_attribute_define_handler(GtAdhocInstr* instr, GtAdhocThread* f) {
    if (!instr) return;
    GtAdhocObject* value = nullptr;
    if (f && f->stack) {
        u32* slot = static_cast<u32*>(adhoc_stack_pop(f));
        if (slot && *slot) value = gp<GtAdhocObject>(*slot);
    }
    GtAdhocSymbol* sym = gp<GtAdhocSymbol>(instr->operands[0].sym);
    GtAdhocString* sym_text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
    if (!sym || !sym_text) return;
    std::string name(reinterpret_cast<const char*>(sym_text), GT_STRING_LEN(sym_text));
    GtAdhocObject* scope = f ? adhoc_frame_get_scope(f) : nullptr;
    readable_define_scope_attribute(scope, name.c_str(), value);
}
void readable_class_define_handler(GtAdhocInstr* instr, GtAdhocThread* f) {
    GtAdhocSymbol* sym = instr ? gp<GtAdhocSymbol>(instr->operands[0].sym) : nullptr;
    GtAdhocString* sym_text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
    std::string name = sym_text ? std::string(reinterpret_cast<const char*>(sym_text), GT_STRING_LEN(sym_text)) : std::string();
    if (name.empty()) return;
    auto& cls_methods = (*readable_class_methods())[name];
    cls_methods.methods.clear();
    cls_methods.bases.clear();
    cls_methods.attributes.clear();
    if (instr) {
        GtAdhocSymbolVec bases = gt_instr_symvec_get(instr, 1);
        u32* bb = gp<u32>(bases.begin);
        u32* be = gp<u32>(bases.end);
        for (u32* p = bb; p && p < be; ++p) {
            GtAdhocSymbol* bs = gp<GtAdhocSymbol>(*p);
            GtAdhocString* bs_text = bs ? gp<GtAdhocString>(bs->text) : nullptr;
            if (!bs || !bs_text) continue;
            std::string b(reinterpret_cast<const char*>(bs_text), GT_STRING_LEN(bs_text));
            const size_t sep = b.rfind("::");
            if (sep != std::string::npos) b = b.substr(sep + 2);
            if (!b.empty()) cls_methods.bases.push_back(b);
        }
    }
    auto* cls = static_cast<ClassObj*>(gt_alloc(sizeof(ClassObj) + kAllocHeadroom, 8));
    gt_hvalue_base_ctor(reinterpret_cast<GtAdhocObject*>(cls));
    cls->base.vtbl = gslot(class_vtable());
    std::snprintf(cls->name, sizeof(cls->name), "%s", name.c_str());
    g_readable_current_class = reinterpret_cast<GtAdhocObject*>(cls);
    if (f) gt_frame_push_scope(f, g_readable_current_class);
}
static void readable_copy_define_defaults(GtAdhocThread* f, GtAdhocParam* begin, GtAdhocParam* end) {
    if (!begin || !end || end <= begin || !f || !f->stack) return;
    u32 count = static_cast<u32>(end - begin);
    u32* slots = static_cast<u32*>(adhoc_stack_peek(f, count));
    if (!slots) return;
    for (u32 i = 0; i < count; ++i) {
        if (static_cast<void*>(&begin[i].value) != static_cast<void*>(&slots[i])) {
            gt_holder_assign(&begin[i].value, gp<GtAdhocObject>(slots[i]));
        }
    }
}
static GtAdhocCode* readable_copy_code_for_define(GtAdhocInstr* instr, GtAdhocThread* f) {
    GtAdhocCode* src = instr ? gp<GtAdhocCode>(instr->operands[1].code) : nullptr;
    if (!src) return nullptr;
    auto* code = static_cast<GtAdhocCode*>(gt_alloc(0x34, 4));
    adhoc_hcode_copy(code, src);
    GtAdhocCode* fcode = f ? gp<GtAdhocCode>(f->code) : nullptr;
    GtAdhocInst* finst = fcode ? gp<GtAdhocInst>(fcode->inst) : nullptr;
    u32 version = finst ? finst->version : 12u;
    if (version >= 8u) readable_copy_define_defaults(f, gp<GtAdhocParam>(code->captured_begin), gp<GtAdhocParam>(code->captured_end));
    if (version > 6u) readable_copy_define_defaults(f, gp<GtAdhocParam>(code->params_begin), gp<GtAdhocParam>(code->params_end));
    GtAdhocObject* scope = f ? adhoc_frame_get_scope(f) : nullptr;
    adhoc_hcode_set_scope(code, scope);
    return code;
}
void readable_function_define_handler(GtAdhocInstr* instr, GtAdhocThread* f) {
    if (!instr) return;
    GtAdhocSymbol* sym = gp<GtAdhocSymbol>(instr->operands[0].sym);
    GtAdhocString* sym_text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
    if (!sym || !sym_text) return;
    std::string name(reinterpret_cast<const char*>(sym_text), GT_STRING_LEN(sym_text));
    GtAdhocCode* code = readable_copy_code_for_define(instr, f);
    if (!code) return;
    GtAdhocObject* scope = f ? adhoc_frame_get_scope(f) : nullptr;
    if (scope && vtblp(scope) ==module_vtable()) {
        auto* mod = reinterpret_cast<ModuleObj*>(scope);
        if (!mod->methods) mod->methods = new std::unordered_map<std::string, GtAdhocCode*>();
        (*mod->methods)[name] = code;
    } else if (scope && vtblp(scope) ==class_vtable()) {
        auto* cls = reinterpret_cast<ClassObj*>(scope);
        (*readable_class_methods())[cls->name].methods[name] = code;
    } else if (g_readable_current_class) {
        auto* cls = reinterpret_cast<ClassObj*>(g_readable_current_class);
        (*readable_class_methods())[cls->name].methods[name] = code;
    }
}
void readable_import_handler(GtAdhocInstr* instr, GtAdhocThread* f) {
    (void)instr;
    (void)f;
}
void readable_method_define_handler(GtAdhocInstr* instr, GtAdhocThread* f) {
    (void)f;
    if (!g_readable_current_class || !instr) return;
    auto* cls = reinterpret_cast<ClassObj*>(g_readable_current_class);
    GtAdhocSymbol* sym = gp<GtAdhocSymbol>(instr->operands[0].sym);
    GtAdhocString* sym_text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
    std::string name = sym_text ? std::string(reinterpret_cast<const char*>(sym_text), GT_STRING_LEN(sym_text)) : std::string();
    GtAdhocCode* code = gp<GtAdhocCode>(instr->operands[1].code);
    if (!name.empty() && code) (*readable_class_methods())[cls->name].methods[name] = code;
}
void readable_leave_handler(GtAdhocInstr* instr, GtAdhocThread* f) {
    if (g_readable_current_class) g_readable_current_class = nullptr;
    u32 saved_pc = instr->operands[0].u;
    u32 saved_stack = instr->operands[1].u;
    adhoc_stack_clear_above_locals(f, 0);
    adhoc_stack_clear_locals(f, saved_stack);
    u32* cbegin = gp<u32>(f->control_begin);
    u32* cend = gp<u32>(f->control_end);
    while (cbegin && cend && (u32)(saved_pc + f->base_pc) < (u32)(cend - cbegin)) {
        GtAdhocControlEntry* entry = gp<GtAdhocControlEntry>(cend[-1]);
        gfn<GtFn_GtAdhocFrameEntryVtbl_restore>(fvtblp(entry)->restore)(entry, f);
        gfn<GtFn_GtAdhocFrameEntryVtbl_destroy>(fvtblp(entry)->destroy)(entry);
        cend = cend - 1;
        f->control_end = gslot(cend);
    }
}
const char* readable_value_kind_name(const GtAdhocObject* obj) {
    if (!obj || !obj->vtbl) return "nil";
    const GtAdhocValueVtbl* vt = vtblp(obj);
    if (vt == &gt_value_int_vtable_004b4578) return "int";
    if (vt == &gt_value_bool_vtable_004b8c00) return "bool";
    if (vt == &gt_value_float_vtable_004b7f20) return "float";
    if (vt == &gt_value_long_vtable_004b4688) return "long";
    if (vt == &g_vt_double) return "double";
    if (vt == &g_vt_hstring || vt == &gt_value_vtable_004b2b88) return "string";
    if (vt == readable_array_vtable()) return "array";
    if (vt == readable_map_vtable_slot()) return "map";
    if (vt == module_vtable()) return "module";
    if (vt == class_vtable()) return "class";
    if (vt == instance_vtable()) return "object";
    if (vt == bound_vtable()) return "method";
    if (vt == &g_vt_builtin || vt == &g_vt_native || vt == &g_vt_attr) return "native";
    return "scalar";
}
void vt_builtin_assign_from(GtAdhocObject* self, void* value_slot) {
    (void)value_slot;
    auto* fn = reinterpret_cast<BuiltinObj*>(self);
    const char* kind = fn && fn->receiver ? readable_value_kind_name(fn->receiver) : "native";
    int pc = -1, line = -1;
    readable_last_instruction_context(-1, &pc, &line);
    readable_raise("TYPE_ERROR", std::string("attribute assignment on ") + kind, pc, line, "");
}
const GtAdhocValueVtbl* builtin_vtable() {
    static bool init = false;
    if (!init) {
        g_vt_builtin = make_vtbl("builtin");
        g_vt_builtin.call = gfn_slot(vt_builtin_call);
        g_vt_builtin.value_1c = gfn_slot(vt_bound_value);
        g_vt_builtin.assign_copy = gfn_slot(vt_self_assign_copy);
        g_vt_builtin.assign_from = gfn_slot(vt_builtin_assign_from);
        g_vt_builtin.is_defined_value = gfn_slot(vt_self_defined);
        init = true;
    }
    return &g_vt_builtin;
}
static std::string readable_fmt_pad(const std::string& sign, const std::string& prefix,
                                    const std::string& digits, int width, bool left, bool zero) {
    int len = (int)(sign.size() + prefix.size() + digits.size());
    int pad = width > len ? width - len : 0;
    if (left) return sign + prefix + digits + std::string(pad, ' ');
    if (zero && !left) return sign + prefix + std::string(pad, '0') + digits;
    return std::string(pad, ' ') + sign + prefix + digits;
}
static std::string readable_fmt_radix(uint64_t v, int base, bool upper) {
    const char* digs = upper ? "0123456789ABCDEF" : "0123456789abcdef";
    if (v == 0) return "0";
    std::string s;
    while (v) { s.push_back(digs[v % base]); v /= base; }
    std::reverse(s.begin(), s.end());
    return s;
}
static bool readable_fmt_truthy_int(GtAdhocObject* o, int64_t* out) {
    *out = 0;
    if (!o) return true;
    if (vtblp(o) ==&gt_value_int_vtable_004b4578) {
        *out = (int64_t)(int32_t)reinterpret_cast<GtAdhocValue*>(o)->value_14;
        return true;
    }
    if (vtblp(o) ==&gt_value_bool_vtable_004b8c00) {
        *out = reinterpret_cast<GtAdhocBoolValue*>(o)->value_14 ? 1 : 0;
        return true;
    }
    if (vtblp(o) ==&gt_value_long_vtable_004b4688) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
        *out = (int64_t)(((uint64_t)lv->hi_1c << 32) | lv->lo_18);
        return true;
    }
    if (vtblp(o) ==&gt_value_float_vtable_004b7f20) {
        *out = (int64_t)reinterpret_cast<GtAdhocFloatValue*>(o)->value_14;
        return true;
    }
    if (vtblp(o) ==&g_vt_double) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
        uint64_t bits = ((uint64_t)lv->hi_1c << 32) | lv->lo_18;
        double d = 0.0;
        std::memcpy(&d, &bits, sizeof(d));
        *out = (int64_t)d;
        return true;
    }
    return true;
}
static double readable_fmt_double(GtAdhocObject* o) {
    if (!o) return 0.0;
    if (vtblp(o) ==&gt_value_int_vtable_004b4578)
        return (double)(int32_t)reinterpret_cast<GtAdhocValue*>(o)->value_14;
    if (vtblp(o) ==&gt_value_bool_vtable_004b8c00)
        return reinterpret_cast<GtAdhocBoolValue*>(o)->value_14 ? 1.0 : 0.0;
    if (vtblp(o) ==&gt_value_float_vtable_004b7f20)
        return (double)reinterpret_cast<GtAdhocFloatValue*>(o)->value_14;
    if (vtblp(o) ==&g_vt_double) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
        uint64_t bits = ((uint64_t)lv->hi_1c << 32) | lv->lo_18;
        double d = 0.0;
        std::memcpy(&d, &bits, sizeof(d));
        return d;
    }
    if (vtblp(o) ==&gt_value_long_vtable_004b4688) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
        return (double)(int64_t)(((uint64_t)lv->hi_1c << 32) | lv->lo_18);
    }
    return 0.0;
}
// EBOOT 0x0029a8e8 decimal power table (0x48fd10): 10^k accumulated by
// repeated multiplication/division from 1.0, so its rounding error is visible
// in the game's fixed-point output.  Keep double arithmetic here (not long
// double) to match the PSP f64 loop.
static double readable_game_pow10(int k) {
    double v = 1.0;
    if (k >= 0) {
        for (int i = 0; i < k; ++i) v *= 10.0;
    } else {
        for (int i = 0; i < -k; ++i) v /= 10.0;
    }
    return v;
}

struct ReadableNormDouble {
    int exp_bits;
    uint64_t mant;
};

static ReadableNormDouble readable_norm_double_bits(uint64_t bits) {
    ReadableNormDouble out{};
    out.exp_bits = (int)((bits >> 52) & 0x7ffu);
    uint64_t frac = bits & ((1ull << 52) - 1ull);
    out.mant = out.exp_bits == 0 ? frac : ((1ull << 52) | frac);
    return out;
}

// Rust format!("{:e}", x) shortest scientific exponent = floor(log10(x)).
static int readable_decimal_exponent(double x) {
    char buf[64];
    auto res = std::to_chars(buf, buf + sizeof(buf), x, std::chars_format::scientific);
    if (res.ec == std::errc()) {
        std::size_t len = (std::size_t)(res.ptr - buf);
        std::size_t epos = std::string_view(buf, len).find('e');
        if (epos != std::string_view::npos) {
            std::size_t p = epos + 1;
            int sign = 1;
            if (p < len && (buf[p] == '+' || buf[p] == '-')) {
                if (buf[p] == '-') sign = -1;
                ++p;
            }
            int v = 0;
            while (p < len && buf[p] >= '0' && buf[p] <= '9') {
                v = v * 10 + (buf[p] - '0');
                ++p;
            }
            return sign * v;
        }
    }
    return (int)std::floor(std::log10(x));
}

// Port of the EBOOT 0x0029a8e8 fixed-point digit loop (matching gtts-vm):
// normalized 53-bit mantissa division by the 10^k table, truncating each
// digit and preserving the table's accumulated approximation error.
static std::string readable_fmt_fixed_abs(double x, int precision) {
    if (precision < 0) precision = 6;
    if (std::isnan(x)) return "nan";
    if (std::isinf(x)) return "inf";
    if (precision > 4096) {
        int need = std::snprintf(nullptr, 0, "%.*f", precision, x);
        if (need <= 0) return std::string();
        std::string out((std::size_t)need, '\0');
        std::snprintf(out.data(), out.size() + 1, "%.*f", precision, x);
        return out;
    }
    if (x == 0.0) {
        if (precision == 0) return "0";
        return std::string("0.") + std::string((std::size_t)precision, '0');
    }

    uint64_t bits = 0;
    std::memcpy(&bits, &x, sizeof(bits));
    ReadableNormDouble nd = readable_norm_double_bits(bits);
    int exp_cur = nd.exp_bits;
    uint64_t rem = nd.mant;
    if (rem == 0) {
        if (precision == 0) return "0";
        return std::string("0.") + std::string((std::size_t)precision, '0');
    }

    int exp10 = readable_decimal_exponent(x);
    std::size_t point_pos = 0;
    std::size_t digits_count = 0;
    if (exp10 < 0) {
        exp10 = 0;
        point_pos = 1;
        digits_count = (std::size_t)precision + 1u;
    } else {
        point_pos = (std::size_t)exp10 + 1u;
        digits_count = (std::size_t)precision + 1u + (std::size_t)exp10;
    }
    if (precision == 0) point_pos = digits_count;

    double table_10 = readable_game_pow10(exp10);
    std::string bytes;
    bytes.reserve(digits_count + 1u);
    std::size_t idx = 0;
    std::size_t last_sig = 0;
    for (std::size_t i = 0; i < digits_count; ++i) {
        uint64_t pbits = 0;
        std::memcpy(&pbits, &table_10, sizeof(pbits));
        ReadableNormDouble d = readable_norm_double_bits(pbits);
        uint64_t q = 0;
        if (d.mant != 0) {
            int diff = exp_cur - d.exp_bits;
            if (diff >= 0) {
                unsigned __int128 shifted = diff >= 128
                    ? (unsigned __int128)0
                    : ((unsigned __int128)rem << diff);
                q = (uint64_t)(shifted / d.mant);
                rem = (uint64_t)(shifted % d.mant);
                exp_cur = d.exp_bits;
                while (rem != 0 && rem < (1ull << 52)) {
                    rem <<= 1;
                    --exp_cur;
                }
            }
        }
        if (idx == point_pos) {
            bytes.push_back('.');
            ++idx;
            last_sig = point_pos;
        }
        unsigned digit = (unsigned)(q < 15 ? q : 15);
        bytes.push_back((char)('0' + digit));
        ++idx;
        if (q != 0) last_sig = idx;
        table_10 /= 10.0;
    }

    if (precision != 0) {
        std::size_t last = last_sig;
        if (point_pos == last) ++last;
        std::size_t desired = (std::size_t)precision + (std::size_t)exp10 + 2u;
        std::size_t trailing = desired > last ? desired - last : 0;
        std::size_t take = last < bytes.size() ? last : bytes.size();
        std::string out;
        out.reserve(take + trailing);
        out.append(bytes.data(), take);
        out.append(trailing, '0');
        return out;
    }
    std::string out = bytes.substr(0, std::min(digits_count, bytes.size()));
    if (out.size() > 1 && out[0] == '0') out.erase(0, 1);
    return out;
}

static std::string readable_fmt_fixed_signed(double x, int precision) {
    const char* sign = std::signbit(x) ? "-" : "";
    return std::string(sign) + readable_fmt_fixed_abs(std::fabs(x), precision);
}

static std::string readable_fmt_scientific_abs(double x, int frac_digits, bool upper, bool hash,
                                               bool strip_zeros) {
    if (std::isnan(x)) return "nan";
    if (std::isinf(x)) return "inf";
    int exp10 = 0;
    if (x != 0.0) exp10 = readable_decimal_exponent(x);
    double mantissa = x == 0.0 ? 0.0 : x / std::pow(10.0, (double)exp10);
    if (mantissa >= 10.0) {
        mantissa /= 10.0;
        ++exp10;
    } else if (mantissa > 0.0 && mantissa < 1.0) {
        mantissa *= 10.0;
        --exp10;
    }
    std::string body = readable_fmt_fixed_abs(mantissa, frac_digits);
    if (strip_zeros && body.find('.') != std::string::npos) {
        while (!body.empty() && body.back() == '0') body.pop_back();
        if (!body.empty() && body.back() == '.' && !hash) body.pop_back();
    }
    if (frac_digits == 0 && hash && body.find('.') == std::string::npos) body.push_back('.');
    char e = upper ? 'E' : 'e';
    char sign = exp10 < 0 ? '-' : '+';
    unsigned mag = (unsigned)(exp10 < 0 ? -exp10 : exp10);
    char ebuf[16];
    std::snprintf(ebuf, sizeof(ebuf), "%c%c%02u", e, sign, mag);
    body += ebuf;
    return body;
}

static std::string readable_fmt_arg_string(GtAdhocObject* o) {
    if (!o) return "";
    if (vtblp(o) ==&g_vt_hstring || vtblp(o) ==&gt_value_vtable_004b2b88)
        return readable_object_text(o);
    if (vtblp(o) ==&gt_value_int_vtable_004b4578)
        return std::to_string((int32_t)reinterpret_cast<GtAdhocValue*>(o)->value_14);
    if (vtblp(o) ==&gt_value_bool_vtable_004b8c00)
        return reinterpret_cast<GtAdhocBoolValue*>(o)->value_14 ? "true" : "false";
    if (vtblp(o) ==&gt_value_long_vtable_004b4688) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(o);
        return std::to_string((uint64_t)(((uint64_t)lv->hi_1c << 32) | lv->lo_18));
    }
    if (vtblp(o) ==&gt_value_float_vtable_004b7f20) {
        return readable_fmt_fixed_signed((double)reinterpret_cast<GtAdhocFloatValue*>(o)->value_14, 8);
    }
    if (vtblp(o) ==&g_vt_double) {
        return readable_fmt_fixed_signed(readable_fmt_double(o), 16);
    }
    return readable_scalar_text(o);
}
static std::string readable_do_format(GtAdhocObject* receiver, u32 argc, GtAdhocObject** args) {
    std::string fmt = receiver ? readable_fmt_arg_string(receiver) : std::string();
    std::string out;
    size_t i = 0;
    u32 argi = 0;
    auto next_arg = [&]() -> GtAdhocObject* {
        return argi < argc ? args[argi++] : nullptr;
    };
    while (i < fmt.size()) {
        char c = fmt[i++];
        if (c != '%') { out.push_back(c); continue; }
        if (i >= fmt.size()) break; // trailing '%' is dropped by EBOOT
        if (fmt[i] == '%') { out.push_back('%'); i++; continue; }
        const size_t spec_start = i;
        bool left = false, plus = false, zero = false, space = false, alt = false;
        while (i < fmt.size()) {
            char f = fmt[i];
            if (f == '-') left = true;
            else if (f == '+') plus = true;
            else if (f == '0') zero = true;
            else if (f == ' ') space = true;
            else if (f == '#') alt = true;
            else break;
            i++;
        }
        int width = 0;
        while (i < fmt.size() && fmt[i] >= '0' && fmt[i] <= '9') {
            width = width * 10 + (fmt[i] - '0');
            i++;
        }
        int prec = -1;
        if (i < fmt.size() && fmt[i] == '.') {
            i++;
            prec = 0;
            while (i < fmt.size() && fmt[i] >= '0' && fmt[i] <= '9') {
                prec = prec * 10 + (fmt[i] - '0');
                i++;
            }
        }
        int lflag = 0;
        while (i < fmt.size() && fmt[i] == 'l') { lflag++; i++; }
        if (i >= fmt.size()) { i = spec_start; continue; }
        char conv = fmt[i++];
        const bool takes_arg = conv == 'd' || conv == 'i' || conv == 'u' || conv == 'x' ||
                               conv == 'X' || conv == 'o' || conv == 'p' || conv == 't' ||
                               conv == 's' || conv == 'c' || conv == 'f' || conv == 'e' ||
                               conv == 'E' || conv == 'g' || conv == 'G';
        GtAdhocObject* arg = takes_arg ? next_arg() : nullptr;
        if (conv == 'd' || conv == 'i') {
            int64_t v = 0;
            readable_fmt_truthy_int(arg, &v);
            if (lflag == 0) v = (int64_t)(int32_t)v;
            bool neg = v < 0;
            uint64_t mag = neg ? (uint64_t)(-(v + 1)) + 1 : (uint64_t)v;
            std::string digits = readable_fmt_radix(mag, 10, false);
            if (prec >= 0 && (int)digits.size() < prec)
                digits = std::string(prec - (int)digits.size(), '0') + digits;
            std::string sign = neg ? "-" : (plus ? "+" : (space ? " " : ""));
            out += readable_fmt_pad(sign, "", digits, width, left, zero && prec < 0);
        } else if (conv == 'u' || conv == 'x' || conv == 'X' || conv == 'o' || conv == 'p') {
            int64_t sv = 0;
            readable_fmt_truthy_int(arg, &sv);
            uint64_t uv = lflag > 0 ? (uint64_t)sv : (uint64_t)(uint32_t)sv;
            int base = conv == 'u' ? 10 : (conv == 'o' ? 8 : 16);
            bool upper = conv == 'X';
            std::string prefix;
            if (conv == 'p') { prefix = "0x"; base = 16; upper = false; }
            else if (alt && base == 16) prefix = upper ? "0X" : "0x";
            else if (alt && base == 8 && uv != 0) prefix = "0";
            std::string digits = readable_fmt_radix(uv, base, upper);
            if (prec >= 0 && (int)digits.size() < prec)
                digits = std::string(prec - (int)digits.size(), '0') + digits;
            out += readable_fmt_pad("", prefix, digits, width, left, zero && prec < 0);
        } else if (conv == 't') {
            int64_t v = 0;
            readable_fmt_truthy_int(arg, &v);
            if (lflag == 0) v = (int64_t)(int32_t)v;
            bool neg = v < 0;
            uint64_t mag = neg ? (uint64_t)(-(v + 1)) + 1 : (uint64_t)v;
            std::string digits = readable_fmt_radix(mag, 10, false);
            int tp = prec < 0 ? 0 : prec;
            if (tp > 0) {
                while ((int)digits.size() <= tp) digits.insert(digits.begin(), '0');
                digits.insert(digits.end() - tp, '.');
            }
            std::string sign = neg ? "-" : (plus ? "+" : (space ? " " : ""));
            out += readable_fmt_pad(sign, "", digits, width, left, zero && prec < 0);
        } else if (conv == 's') {
            std::string s = readable_fmt_arg_string(arg);
            if (prec >= 0 && (int)s.size() > prec) s.resize((size_t)prec);
            if ((int)s.size() < width) {
                if (left) s.append((size_t)(width - (int)s.size()), ' ');
                else s = std::string((size_t)(width - (int)s.size()), ' ') + s;
            }
            out += s;
        } else if (conv == 'c') {
            int64_t v = 0;
            readable_fmt_truthy_int(arg, &v);
            std::string s(1, (char)(unsigned char)(v & 0xff));
            if ((int)s.size() < width) {
                if (left) s.append((size_t)(width - (int)s.size()), ' ');
                else s = std::string((size_t)(width - (int)s.size()), ' ') + s;
            }
            out += s;
        } else if (conv == 'f') {
            double d = readable_fmt_double(arg);
            int p = prec >= 0 ? prec : 6;
            std::string body = readable_fmt_fixed_abs(std::fabs(d), p);
            if (p == 0 && alt) body.push_back('.');
            std::string sign;
            if (std::signbit(d)) sign = "-";
            else if (plus) sign = "+";
            else if (space) sign = " ";
            out += readable_fmt_pad(sign, "", body, width, left, zero);
        } else if (conv == 'e' || conv == 'E') {
            double d = readable_fmt_double(arg);
            int p = prec >= 0 ? prec : 6;
            std::string body = readable_fmt_scientific_abs(std::fabs(d), p, conv == 'E', alt, false);
            std::string sign;
            if (std::signbit(d)) sign = "-";
            else if (plus) sign = "+";
            else if (space) sign = " ";
            out += readable_fmt_pad(sign, "", body, width, left, zero);
        } else if (conv == 'g' || conv == 'G') {
            // EBOOT %g stays in the fixed branch: default precision 6, explicit
            // precision N means N fractional digits (matching gtts-vm/oracle).
            double d = readable_fmt_double(arg);
            int p = prec >= 1 ? prec : 6;
            std::string body = readable_fmt_fixed_abs(std::fabs(d), p);
            if (p == 0 && alt) body.push_back('.');
            std::string sign;
            if (std::signbit(d)) sign = "-";
            else if (plus) sign = "+";
            else if (space) sign = " ";
            out += readable_fmt_pad(sign, "", body, width, left, zero);
        } else {
            // EBOOT drops the '%' and rescans the whole spec text literally.
            i = spec_start;
        }
    }
    return out;
}
GtAdhocObject* readable_make_builtin(const char* name, GtAdhocObject* receiver) {
    auto* fn = static_cast<BuiltinObj*>(gt_alloc(sizeof(BuiltinObj) + kAllocHeadroom, 8));
    gt_hvalue_base_ctor(reinterpret_cast<GtAdhocObject*>(fn));
    fn->base.vtbl = gslot(builtin_vtable());
    fn->name = name;
    fn->receiver = receiver;
    if (receiver) gt_obj_retain(receiver);
    return reinterpret_cast<GtAdhocObject*>(fn);
}
static double readable_receiver_double(GtAdhocObject* recv) {
    if (!recv || !recv->vtbl) return 0.0;
    if (vtblp(recv) ==&gt_value_int_vtable_004b4578) return static_cast<double>(static_cast<s32>(reinterpret_cast<GtAdhocValue*>(recv)->value_14));
    if (vtblp(recv) ==&gt_value_bool_vtable_004b8c00) return reinterpret_cast<GtAdhocBoolValue*>(recv)->value_14 ? 1.0 : 0.0;
    if (vtblp(recv) ==&gt_value_float_vtable_004b7f20) return static_cast<double>(reinterpret_cast<GtAdhocFloatValue*>(recv)->value_14);
    if (vtblp(recv) ==&gt_value_long_vtable_004b4688) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(recv);
        return static_cast<double>(static_cast<s64>((static_cast<u64>(lv->hi_1c) << 32) | lv->lo_18));
    }
    if (vtblp(recv) ==&g_vt_double) {
        auto* lv = reinterpret_cast<GtAdhocLongValue*>(recv);
        u64 bits = (static_cast<u64>(lv->hi_1c) << 32) | lv->lo_18;
        double d = 0.0;
        std::memcpy(&d, &bits, sizeof(d));
        return d;
    }
    if (vtblp(recv) ==&g_vt_hstring || vtblp(recv) ==&gt_value_vtable_004b2b88) {
        std::string text = readable_object_text(recv);
        return std::strtod(text.c_str(), nullptr);
    }
    return 0.0;
}
static void readable_push_new_value(GtAdhocThread* th, GtAdhocObject* res) {
    adhoc_stack_push(th, &res);
    if (res) gt_obj_release(res);
}
void vt_builtin_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv) {
    auto* fn = reinterpret_cast<BuiltinObj*>(self);
    GtAdhocObject* frame_obj = out_slot ? pget<GtAdhocObject>(out_slot) : nullptr;
    auto* th = reinterpret_cast<GtAdhocThread*>(frame_obj);
    std::vector<GtAdhocObject*> argobjs(argc);
    u32* argv_slots = static_cast<u32*>(argv);
    for (u32 i = 0; i < argc; ++i) argobjs[i] = argv_slots ? gp<GtAdhocObject>(argv_slots[i]) : nullptr;
    GtAdhocObject** args = argobjs.data();
    const char* name = fn && fn->name ? fn->name : "";
    if (fn && name[0] && th) {
        GtAdhocObject* recv = fn->receiver;
        if (std::strcmp(name, "load") == 0 && recv && vtblp(recv) ==module_vtable()) {
            // Direct-fixture oracle context resolves no module files here;
            // EBOOT Module.load returns bool false when the load yields no code.
            GtAdhocObject* res = nullptr;
            gt_value_new_bool(&res, 0);
            readable_push_new_value(th, res);
            return;
        }
        if (std::strcmp(name, "format") == 0) {
            if (argc == 0) {
                GtAdhocObject* nil = nullptr;
                adhoc_stack_push(th, &nil);
                return;
            }
            std::string text = readable_do_format(recv, argc, args);
            GtAdhocString* gs = str_alloc(text.data(), (u32)text.size());
            GtAdhocObject* res = nullptr;
            gt_value_symbol_from_string(&res, &gs);
            if (gs) str_release_slot_value(gs);
            readable_push_new_value(th, res);
            return;
        }
        // EBOOT Object-interface primitive methods (0x276614) supplied by every
        // HValue; the concrete vtbl/payload performs the conversion.
        if (std::strcmp(name, "toFloat") == 0) {
            float f = (recv && recv->vtbl && vtblp(recv)->to_float) ? gfn<GtFn_GtAdhocValueVtbl_to_float>(vtblp(recv)->to_float)(recv) : static_cast<float>(readable_receiver_double(recv));
            if (recv && (vtblp(recv) ==&g_vt_hstring || vtblp(recv) ==&gt_value_vtable_004b2b88))
                f = static_cast<float>(readable_receiver_double(recv));
            if (recv && vtblp(recv) ==&gt_value_int_vtable_004b4578) f = static_cast<float>(static_cast<s32>(reinterpret_cast<GtAdhocValue*>(recv)->value_14));
            GtAdhocObject* res = nullptr;
            gt_value_new_float_bits(reinterpret_cast<u32*>(&res), f);
            readable_push_new_value(th, res);
            return;
        }
        if (std::strcmp(name, "toDouble") == 0) {
            double d = readable_receiver_double(recv);
            u64 bits = 0;
            std::memcpy(&bits, &d, sizeof(bits));
            GtAdhocObject* res = nullptr;
            gt_value_new_double(reinterpret_cast<u32*>(&res), nullptr, static_cast<u32>(bits), static_cast<u32>(bits >> 32));
            readable_push_new_value(th, res);
            return;
        }
        if (std::strcmp(name, "toInt") == 0 || std::strcmp(name, "toUInt") == 0 ||
            std::strcmp(name, "toByte") == 0 || std::strcmp(name, "toShort") == 0 ||
            std::strcmp(name, "toUByte") == 0 || std::strcmp(name, "toUShort") == 0) {
            s32 v = (recv && recv->vtbl && vtblp(recv)->to_int) ? gfn<GtFn_GtAdhocValueVtbl_to_int>(vtblp(recv)->to_int)(recv) : static_cast<s32>(readable_receiver_double(recv));
            if (recv && vtblp(recv) ==&g_vt_hstring) v = static_cast<s32>(std::strtol(readable_object_text(recv).c_str(), nullptr, 0));
            u32 out = static_cast<u32>(v);
            if (std::strcmp(name, "toByte") == 0) out = static_cast<u32>(static_cast<s8>(v));
            else if (std::strcmp(name, "toShort") == 0) out = static_cast<u32>(static_cast<s16>(v));
            else if (std::strcmp(name, "toUByte") == 0) out = static_cast<u8>(v);
            else if (std::strcmp(name, "toUShort") == 0) out = static_cast<u16>(v);
            GtAdhocObject* res = nullptr;
            gt_value_new_int(&res, out);
            readable_push_new_value(th, res);
            return;
        }
        if (std::strcmp(name, "toLong") == 0 || std::strcmp(name, "toULong") == 0) {
            u64 v = (recv && recv->vtbl && vtblp(recv)->to_long) ? gfn<GtFn_GtAdhocValueVtbl_to_long>(vtblp(recv)->to_long)(recv) : static_cast<u64>(static_cast<s64>(readable_receiver_double(recv)));
            if (recv && vtblp(recv) ==&g_vt_hstring) v = static_cast<u64>(std::strtoll(readable_object_text(recv).c_str(), nullptr, 0));
            GtAdhocObject* res = nullptr;
            if (std::strcmp(name, "toULong") == 0) gt_value_new_ulong(reinterpret_cast<u32*>(&res), nullptr, static_cast<u32>(v), static_cast<u32>(v >> 32));
            else gt_value_new_long(reinterpret_cast<u32*>(&res), v);
            readable_push_new_value(th, res);
            return;
        }
        if (std::strcmp(name, "toBool") == 0) {
            GtAdhocObject* res = nullptr;
            gt_value_new_bool(&res, readable_to_bool(recv) ? 1 : 0);
            readable_push_new_value(th, res);
            return;
        }
        if (std::strcmp(name, "toString") == 0 || std::strcmp(name, "toSymbol") == 0) {
            std::string text = readable_scalar_text(recv);
            if (text.empty()) text = readable_object_text(recv);
            GtAdhocString* gs = str_alloc(text.data(), static_cast<u32>(text.size()));
            GtAdhocObject* res = nullptr;
            gt_value_symbol_from_string(&res, &gs);
            if (gs) str_release_slot_value(gs);
            readable_push_new_value(th, res);
            return;
        }
        if (std::strcmp(name, "getObjectAttribute") == 0) {
            GtAdhocObject* res = nullptr;
            GtAdhocObject* key_obj = (argc > 0 && args) ? args[0] : nullptr;
            std::string key = key_obj ? readable_scalar_text(key_obj) : std::string();
            if (recv && vtblp(recv) ==readable_map_vtable_slot()) {
                auto* m = reinterpret_cast<MapObj*>(recv);
                for (u32 i = 0; i < m->count && i < 64; ++i) {
                    GtAdhocObject* k = m->keys[i];
                    if (!k) continue;
                    if (readable_scalar_text(k) == key || readable_object_text(k) == key) {
                        res = m->values[i];
                        break;
                    }
                }
            }
            // Scalar HValue base implementation and missing container keys yield nil.
            adhoc_stack_push(th, &res);
            return;
        }
    }
    int pc = -1, line = -1;
    readable_last_instruction_context(0x06, &pc, &line);
    readable_raise("UNKNOWN_METHOD", std::string("unknown builtin method ") + name, pc, line, "");
}
GtAdhocObject* readable_make_native_fn(const char* name) {
    auto* fn = static_cast<NativeFnObj*>(gt_alloc(sizeof(NativeFnObj) + kAllocHeadroom, 8));
    gt_hvalue_base_ctor(reinterpret_cast<GtAdhocObject*>(fn));
    fn->base.vtbl = gslot(native_vtable());
    fn->name = name;
    return reinterpret_cast<GtAdhocObject*>(fn);
}
GtAdhocObject* readable_make_module_attr(const char* key) {
    GtAdhocObject* attr = readable_make_map_attr(nullptr, key);
    if (attr) reinterpret_cast<AttrObj*>(attr)->kind = 3;
    return attr;
}
GtAdhocObject* readable_make_value_attr(const char* key, GtAdhocObject* value) {
    GtAdhocObject* attr = readable_make_map_attr(nullptr, key);
    if (!attr) return nullptr;
    auto* a = reinterpret_cast<AttrObj*>(attr);
    a->kind = 4;
    a->value = value;
    if (value) gt_obj_retain(value);
    return attr;
}
GtAdhocObject* readable_make_map_attr(MapObj* map, const char* key) {
    auto* attr = static_cast<AttrObj*>(gt_alloc(sizeof(AttrObj) + kAllocHeadroom, 8));
    gt_hvalue_base_ctor(reinterpret_cast<GtAdhocObject*>(attr));
    attr->base.vtbl = gslot(attr_vtable());
    attr->kind = 1;
    attr->map = map;
    std::snprintf(attr->key, sizeof(attr->key), "%s", key ? key : "");
    return reinterpret_cast<GtAdhocObject*>(attr);
}
static std::string readable_obj_text(GtAdhocObject* obj) {
    if (!obj) return {};
    if (vtblp(obj) ==&g_vt_hstring || vtblp(obj) ==&gt_value_vtable_004b2b88) {
        auto* sv = reinterpret_cast<GtAdhocSymbolObject*>(obj);
        GtAdhocSymbol* sym = gp<GtAdhocSymbol>(sv->symbol);
        GtAdhocString* text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
        if (text) return std::string(reinterpret_cast<const char*>(text), GT_STRING_LEN(text));
    }
    return readable_object_text(obj);
}
void vt_attr_value(GtAdhocObject* self, void* a, void* b) {
    (void)b;
    auto* attr = reinterpret_cast<AttrObj*>(self);
    if (!a) return;
    if (attr->kind == 3) {
        GtAdhocObject* old = pget<GtAdhocObject>(a);
        if (old) gt_obj_release(old);
        pset(a, nullptr);
        return;
    }
    if (attr->kind == 4) {
        GtAdhocObject* v = attr->value;
        if (v) gt_obj_retain(v);
        GtAdhocObject* old = pget<GtAdhocObject>(a);
        if (old) gt_obj_release(old);
        pset(a, v);
        return;
    }
    if (attr->kind != 1 || !attr->map) return;
    for (u32 i = 0; i < attr->map->count && i < 64; ++i) {
        GtAdhocObject* k = attr->map->keys[i];
        if (readable_obj_text(k) == attr->key) {
            GtAdhocObject* val = attr->map->values[i];
            if (val) gt_obj_retain(val);
            GtAdhocObject* old = pget<GtAdhocObject>(a);
            if (old) gt_obj_release(old);
            pset(a, val);
            return;
        }
    }
}
void vt_native_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv) {
    auto* fn = reinterpret_cast<NativeFnObj*>(self);
    GtAdhocObject* frame_obj = out_slot ? pget<GtAdhocObject>(out_slot) : nullptr;
    auto* th = reinterpret_cast<GtAdhocThread*>(frame_obj);
    if (!th) return;
    const char* name = fn && fn->name ? fn->name : "";
    if (std::strcmp(name, "bench_error") == 0) {
        // Raise into the innermost TRY_CATCH: unwind stack and jump to catch target.
        u32* cbegin = gp<u32>(th->control_begin);
        u32* cend = gp<u32>(th->control_end);
        if (cbegin && cend && cend > cbegin) {
            GtAdhocControlEntry* entry = gp<GtAdhocControlEntry>(cend[-1]);
            if (entry && entry->vtbl && gfn<GtFn_GtAdhocFrameEntryVtbl_kind>(fvtblp(entry)->kind)(entry) == 2) {
                auto* t = reinterpret_cast<GtAdhocTryEntry*>(entry);
                u32 target = t->target;
                u32 saved = t->saved_top;
                gfn<GtFn_GtAdhocFrameEntryVtbl_destroy>(fvtblp(entry)->destroy)(entry);
                th->control_end = gslot(cend - 1);
                GtAdhocValueStack* stack = gp<GtAdhocValueStack>(th->stack);
                if (stack) stack->top = saved;
                GtAdhocCode* code = gp<GtAdhocCode>(th->code);
                GtAdhocInst* inst = code ? gp<GtAdhocInst>(code->inst) : nullptr;
                u32* begin = inst ? gp<u32>(inst->instr_begin) : nullptr;
                u32* iend = inst ? gp<u32>(inst->instr_end) : nullptr;
                bool compiler_layout = false;
                if (begin && inst) {
                    u32 n = static_cast<u32>(iend - begin);
                    if (target < n && begin[target]) {
                        GtAdhocInstr* ti = gp<GtAdhocInstr>(begin[target]);
                        compiler_layout = ti && (ti->opcode_line & 0xFFu) == 0x0Du;
                    }
                }
                u32 catch_pc = compiler_layout ? target + 2 : target;
                GtAdhocObject* exc = readable_make_builtin("exception", nullptr);
                if (exc) {
                    gt_obj_retain(exc);
                    adhoc_stack_push(th, &exc);
                    gt_obj_release(exc);
                }
                th->pc = gslot(begin + catch_pc);
                adhoc_frame_set_state(th, 3);
                return;
            }
        }
        readable_fail("readable assert: HObject");
        return;
    }
    s32 total = 0;
    std::vector<GtAdhocObject*> argobjs(argc);
    u32* argv_slots = static_cast<u32*>(argv);
    for (u32 i = 0; i < argc; ++i) argobjs[i] = argv_slots ? gp<GtAdhocObject>(argv_slots[i]) : nullptr;
    GtAdhocObject** args = argobjs.data();
    for (u32 i = 0; i < argc && args; ++i) {
        GtAdhocObject* a = args[i];
        if (!a) continue;
        if (vtblp(a) ==&gt_value_int_vtable_004b4578) total += static_cast<s32>(reinterpret_cast<GtAdhocValue*>(a)->value_14);
        else if (vtblp(a) ==&gt_value_bool_vtable_004b8c00) total += reinterpret_cast<GtAdhocBoolValue*>(a)->value_14 ? 1 : 0;
    }
    GtAdhocObject* res = nullptr;
    gt_value_new_int(&res, static_cast<u32>(total));
    adhoc_stack_push(th, &res);
    gt_holder_release(&res);
}
const GtAdhocValueVtbl g_vt_code = make_vtbl("code");
const GtAdhocValueVtbl g_vt_inst = make_vtbl("inst");
const GtAdhocValueVtbl g_vt_thread = make_vtbl("thread");
const GtAdhocValueVtbl* readable_map_vtable_slot() { return &g_vt_map; }
void vt_array_element_get(void* out_slot, GtAdhocObject* self, void* index_slot) {
    auto* a = reinterpret_cast<GtAdhocArray*>(self);
    GtAdhocObject* idx = index_slot ? pget<GtAdhocObject>(index_slot) : nullptr;
    if (idx == nullptr) gt_assert_fail("HObject");
    u32 i = gfn<GtFn_GtAdhocValueVtbl_to_int>(vtblp(idx)->to_int)(idx);
    GtAdhocObject* val = nullptr;
    u32* begin = gp<u32>(a->begin);
    u32* end = gp<u32>(a->end);
    if (begin && i < (u32)(end - begin)) val = gp<GtAdhocObject>(begin[i]);
    if (val) gt_obj_retain(val);
    GtAdhocObject* old = out_slot ? pget<GtAdhocObject>(out_slot) : nullptr;
    if (old) gt_obj_release(old);
    if (out_slot) pset(out_slot, val);
}
void vt_array_get(void* out_slot, GtAdhocObject* self, u32 index) {
    auto* a = reinterpret_cast<GtAdhocArray*>(self);
    u32* begin = gp<u32>(a->begin);
    u32* end = gp<u32>(a->end);
    GtAdhocObject* val = (begin && index < (u32)(end - begin)) ? gp<GtAdhocObject>(begin[index]) : nullptr;
    if (val) gt_obj_retain(val);
    GtAdhocObject* old = out_slot ? pget<GtAdhocObject>(out_slot) : nullptr;
    if (old) gt_obj_release(old);
    if (out_slot) pset(out_slot, val);
}
void vt_array_set(GtAdhocObject* self, u32 index, void* value) {
    auto* a = reinterpret_cast<GtAdhocArray*>(self);
    u32* begin = gp<u32>(a->begin);
    u32* end = gp<u32>(a->end);
    if (!begin || index >= (u32)(end - begin)) return;
    GtAdhocObject* nv = value ? pget<GtAdhocObject>(value) : nullptr;
    if (nv) gt_obj_retain(nv);
    GtAdhocObject* old = gp<GtAdhocObject>(begin[index]);
    if (old) gt_obj_release(old);
    begin[index] = gslot(nv);
}
void vt_array_element_set(GtAdhocObject* self, void* index_out, void* value) { (void)self; (void)index_out; (void)value; }
void vt_map_insert(GtAdhocObject* self, void* key_slot, void* value_slot) {
    auto* m = reinterpret_cast<MapObj*>(self);
    GtAdhocObject* key = key_slot ? pget<GtAdhocObject>(key_slot) : nullptr;
    GtAdhocObject* val = value_slot ? pget<GtAdhocObject>(value_slot) : nullptr;
    if (m->count >= 64) return;
    if (key) gt_obj_retain(key);
    if (val) gt_obj_retain(val);
    m->keys[m->count] = key;
    m->values[m->count] = val;
    m->count += 1;
}
void vt_map_element_get(void* out_slot, GtAdhocObject* self, void* key_slot) {
    auto* m = reinterpret_cast<MapObj*>(self);
    GtAdhocObject* key = key_slot ? pget<GtAdhocObject>(key_slot) : nullptr;
    GtAdhocObject* found = nullptr;
    auto symbol_of = [](GtAdhocObject* o) -> GtAdhocSymbol* {
        if (vtblp(o) == &g_vt_hstring || vtblp(o) == &gt_value_vtable_004b2b88)
            return gp<GtAdhocSymbol>(reinterpret_cast<GtAdhocSymbolObject*>(o)->symbol);
        return nullptr;
    };
    if (key) {
        GtAdhocSymbol* ksym = symbol_of(key);
        GtAdhocString* ktext = ksym ? gp<GtAdhocString>(ksym->text) : nullptr;
        for (u32 i = 0; i < m->count; ++i) {
            GtAdhocObject* k = m->keys[i];
            if (!k) continue;
            if (k == key) { found = m->values[i]; break; }
            GtAdhocSymbol* k2 = symbol_of(k);
            GtAdhocString* kt2 = k2 ? gp<GtAdhocString>(k2->text) : nullptr;
            if (ktext && kt2 && GT_STRING_LEN(ktext) == GT_STRING_LEN(kt2) &&
                std::memcmp(reinterpret_cast<const char*>(ktext), reinterpret_cast<const char*>(kt2), GT_STRING_LEN(ktext)) == 0) {
                found = m->values[i]; break;
            }
        }
    }
    if (found) gt_obj_retain(found);
    GtAdhocObject* old = out_slot ? pget<GtAdhocObject>(out_slot) : nullptr;
    if (old) gt_obj_release(old);
    if (out_slot) pset(out_slot, found);
}
void vt_closure_call(GtAdhocObject* self, void* out_slot, u32 argc, void* argv) {
    auto* fn = reinterpret_cast<ClosureObj*>(self);
    GtAdhocObject* frame_obj = out_slot ? pget<GtAdhocObject>(out_slot) : nullptr;
    auto* thread = reinterpret_cast<GtAdhocThread*>(frame_obj);
    if (!thread || !fn->code_obj) return;
    GtAdhocCode* code = reinterpret_cast<GtAdhocCode*>(fn->code_obj);
    adhoc_call_code(thread, reinterpret_cast<u32*>(&code), &thread->result, static_cast<s32>(argc), static_cast<u32*>(argv));
}
void vt_local_assign_copy(GtAdhocObject* self, void* out_slot) {
    auto* slot = reinterpret_cast<LocalSlotObj*>(self);
    if (slot->stored != nullptr) gt_obj_retain(slot->stored);
    GtAdhocObject* old = out_slot ? pget<GtAdhocObject>(out_slot) : nullptr;
    if (old != nullptr) gt_obj_release(old);
    if (out_slot) pset(out_slot, slot->stored);
}
void vt_local_assign_from(GtAdhocObject* self, void* slots) {
    auto* slot = reinterpret_cast<LocalSlotObj*>(self);
    GtAdhocObject* value = slots ? pget<GtAdhocObject>(slots) : nullptr;
    if (slot->stored != nullptr) gt_obj_release(slot->stored);
    slot->stored = value;
    if (value != nullptr) gt_obj_retain(value);
}
u32 vt_local_is_defined(GtAdhocObject* self) {
    return reinterpret_cast<LocalSlotObj*>(self)->stored != nullptr ? 1u : 0u;
}
void vt_assert_target_assign_copy(GtAdhocObject* self, void* out_slot) {
    (void)self;
    (void)out_slot;
    gt_assert_fail("HValue");
}
void vt_assert_target_assign_from(GtAdhocObject* self, void* slots) {
    (void)self;
    (void)slots;
    gt_assert_fail("HValue");
}
u32 vt_assert_target_is_defined(GtAdhocObject* self) {
    (void)self;
    return 0u;
}
}  // namespace

static const GtAdhocValueVtbl* readable_array_vtable() { return &g_vt_array; }

extern "C" {
const GtAdhocValueVtbl gt_value_int_vtable_004b4578 = g_vt_int;
const GtAdhocValueVtbl gt_value_bool_vtable_004b8c00 = g_vt_bool;
const GtAdhocValueVtbl gt_value_float_vtable_004b7f20 = g_vt_float;
const GtAdhocValueVtbl gt_value_long_vtable_004b4688 = g_vt_long;
const GtAdhocValueVtbl gt_value_vtable_004b2b88 = g_vt_symbol;
const GtAdhocValueVtbl gt_hcode_vtable_004b2c98 = g_vt_code;
const GtAdhocValueVtbl gt_hinst_vtable_004d1798 = g_vt_inst;
const GtAdhocValueVtbl gt_thread_vtable_004c7980 = g_vt_thread;

// ---- value stack / thread ------------------------------------------------------
static GtAdhocObject* g_thread_current = nullptr;

void* gt_thread_shared_258b28() {
    // Not thread_local: the VM keeps this address in a 4-byte slot, and thread storage lies above 4 GiB.
    static GtAdhocObject* slot = nullptr;
    return &slot;
}

GtAdhocValueStack* gt_vstack_new_26e818(u32 a, u32 b, u32 c, u32 d) {
    u32 local_base = a + b;
    u32 top = local_base + c;
    u32 cap = top + d;
    auto* stack = static_cast<GtAdhocValueStack*>(std::calloc(1, sizeof(GtAdhocValueStack)));
    stack->static_count = a;
    stack->local_base = local_base;
    stack->top = top;
    stack->capacity = cap;
    stack->stack_base = top;
    stack->max_local = 0;
    stack->max_used = 0;
    stack->items = gslot(std::calloc(cap > 0 ? cap : 1, sizeof(u32)));
    return stack;
}

u32* gt_vstack_resolve_var(GtAdhocValueStack* stack, u32 index, u32* value_slot) {
    (void)index;
    if (!stack) return value_slot;
    u32* slot = &gp<u32>(stack->items)[stack->top];
    if (slot != value_slot) gt_holder_assign(slot, value_slot ? gp<GtAdhocObject>(*value_slot) : nullptr);
    return slot;
}
void gt_vstack_push_0026e8a0(GtAdhocValueStack* stack, void* value_slot) {
    u32 top = stack->top;
    if (top >= stack->capacity) {
        u32 newcap = stack->capacity ? stack->capacity * 2 + 8 : 16;
        if (newcap <= top) newcap = top + 8;
        u32* grown = static_cast<u32*>(std::calloc(newcap, sizeof(u32)));
        if (!grown) readable_fail("gt_vstack_push out of memory");
        u32* items = gp<u32>(stack->items);
        if (items) {
            for (u32 i = 0; i < stack->capacity && i < newcap; ++i) grown[i] = items[i];
            std::free(items);
        }
        stack->items = gslot(grown);
        stack->capacity = newcap;
    }
    u32* slot = &gp<u32>(stack->items)[top];
    if (slot != static_cast<u32*>(value_slot)) {
        gt_holder_assign(slot, value_slot ? pget<GtAdhocObject>(value_slot) : nullptr);
    }
    if (stack->max_used < top) stack->max_used = top;
    stack->top = top + 1;
}

u8 gt_debug_flag_004fb20c = 0;
u8 gt_global_debug_flag_004fb20c = 0;
void gt_vm_role_0025fce8(void) {}
void gt_vm_role_0025fd90(void) {}
void gt_vm_role_0025fde4(void) {}
void gt_vm_role_0025fef4(void) {}
u32 gt_vm_role_table_004fb278[4] = {0, 0, 0, 0};

}  // extern "C"

// ---- string stream -------------------------------------------------------------
namespace {
struct RStringStream {
    u32 vtbl;
    u32 strong_refs;
    u32 weak_refs;
    u32 field_0c;
    u32 field_10;
    u32 source;
    u32 pos;
};
void rstream_read(GtAdhocStream* stream, void* data, u32 len) {
    auto* rs = reinterpret_cast<RStringStream*>(stream);
    GtAdhocString* source = gp<GtAdhocString>(rs->source);
    u32 avail = source ? str_len(source) : 0;
    if (rs->pos >= avail || len == 0) {
        if (len) std::memset(data, 0, len);
        rs->pos += len;
        return;
    }
    u32 take = std::min(len, avail - rs->pos);
    std::memcpy(data, reinterpret_cast<const char*>(source) + rs->pos, take);
    if (take < len) std::memset(static_cast<char*>(data) + take, 0, len - take);
    rs->pos += len;
}
void rstream_write(GtAdhocStream*, const void*, u32) {}
void rstream_dispose_obj(GtAdhocObject* object) {
    auto* rs = reinterpret_cast<RStringStream*>(object);
    GtAdhocString* source = gp<GtAdhocString>(rs->source);
    if (source) {
        str_release_slot_value(source);
        rs->source = 0;
    }
}
void rstream_destroy_obj(GtAdhocObject* object) {
    rstream_dispose_obj(object);
    std::free(object);
}
void rstream_destroy(GtAdhocStream* stream) {
    // Loader calls the named HStringStream destroy before dropping holders; release
    // the source buffer here and let holder refcount destruction free the object.
    rstream_dispose_obj(reinterpret_cast<GtAdhocObject*>(stream));
}
const GtAdhocStreamVtbl g_rstream_vtbl = [] {
    GtAdhocStreamVtbl v{};
    // GtAdhocValueVtbl prefix used by holder refcount: [0]=vtbl, [1]=destroy, [2]=dispose.
    v.slot_000[1] = gfn_slot(reinterpret_cast<GtFn_GtAdhocStreamVtbl_slot_000>(rstream_destroy_obj));
    v.slot_000[2] = gfn_slot(reinterpret_cast<GtFn_GtAdhocStreamVtbl_slot_000>(rstream_dispose_obj));
    v.write = gfn_slot(reinterpret_cast<GtFn_GtAdhocStreamVtbl_write>(rstream_write));
    v.read = gfn_slot(reinterpret_cast<GtFn_GtAdhocStreamVtbl_read>(rstream_read));
    v.destroy = gfn_slot(reinterpret_cast<GtFn_GtAdhocStreamVtbl_destroy>(rstream_destroy));
    return v;
}();
}  // namespace

extern "C" {
void gt_stringstream_new(void* out_slot, void* string_slot) {
    auto* rs = static_cast<RStringStream*>(std::calloc(1, sizeof(RStringStream) + kAllocHeadroom));
    rs->vtbl = gslot(&g_rstream_vtbl);
    rs->strong_refs = 0;
    rs->weak_refs = 0;
    rs->source = gslot(gt_adhoc_empty_string);
    gt_string_assign(&rs->source, string_slot);
    rs->pos = 0;
    auto* obj = reinterpret_cast<GtAdhocObject*>(rs);
    gt_holder_copy(out_slot, &obj);
}
}  // extern "C"

// ---- instruction constructors and vtables -------------------------------------
namespace {
GtAdhocInstrVtbl g_ivtbl[67];
bool g_ivtbl_ready = false;

void readable_exec_jump_if_true(GtAdhocInstr* instr, GtAdhocThread* f) {
    u32* slot = static_cast<u32*>(adhoc_stack_pop(f));
    GtAdhocObject* value = slot ? gp<GtAdhocObject>(*slot) : nullptr;
    if (value == nullptr) gt_assert_fail("HObject");
    bool truth = value->vtbl && vtblp(value)->to_bool ? (gfn<GtFn_GtAdhocValueVtbl_to_bool>(vtblp(value)->to_bool)(value) != 0) : true;
    if (truth) adhoc_jump(f, instr->operands[0].u);
}
void readable_exec_jump_if_false(GtAdhocInstr* instr, GtAdhocThread* f) {
    u32* slot = static_cast<u32*>(adhoc_stack_pop(f));
    GtAdhocObject* value = slot ? gp<GtAdhocObject>(*slot) : nullptr;
    if (value == nullptr) gt_assert_fail("HObject");
    bool truth = value->vtbl && vtblp(value)->to_bool ? (gfn<GtFn_GtAdhocValueVtbl_to_bool>(vtblp(value)->to_bool)(value) != 0) : true;
    if (!truth) adhoc_jump(f, instr->operands[0].u);
}
void instr_set_line(GtAdhocInstr* self, u32 line) {
    // EBOOT instruction vtables: 21 classes have an empty +8 line-setter stub;
    // they retain the previous thread line instead of recording their own line.
    const u32 op = self->opcode_line & 0xFFu;
    switch (op) {
        case 0x01: case 0x08: case 0x0d: case 0x0e: case 0x0f: case 0x17:
        case 0x18: case 0x27: case 0x2c: case 0x2f: case 0x31: case 0x33:
        case 0x35: case 0x36: case 0x37: case 0x39: case 0x3d: case 0x3e:
        case 0x3f: case 0x40: case 0x42:
            return;
        default:
            break;
    }
    self->opcode_line = (line << 8) | (self->opcode_line & 0xFFu);
}
void instr_dispose(GtAdhocInstr*) {}
u32 instr_size(GtAdhocInstr*) { return sizeof(GtAdhocInstr); }
void instr_unsupported_exec(GtAdhocInstr* self, GtAdhocThread* f) {
    char buf[128];
    std::snprintf(buf, sizeof(buf), "readable VM unsupported opcode 0x%02x", self ? (self->opcode_line & 0xFFu) : 0u);
    readable_fail(buf);
    if (f) f->state = 2;  // stop the run loop cleanly so the runner reports the error
}
void readable_exec_logical_and(GtAdhocInstr* instr, GtAdhocThread* f) {
    GtAdhocObject** slot = static_cast<GtAdhocObject**>(adhoc_stack_pop(f));
    GtAdhocObject* value = slot ? *slot : nullptr;
    if (value == nullptr) gt_assert_fail("HObject");
    bool truth = readable_to_bool(value);
    if (!truth) {
        adhoc_jump(f, instr->operands[0].u);
        GtAdhocObject* result = nullptr;
        gt_value_new_bool(&result, 0);
        adhoc_stack_push(f, &result);
        gt_holder_release(&result);
    }
}
void readable_exec_logical_or(GtAdhocInstr* instr, GtAdhocThread* f) {
    GtAdhocObject** slot = static_cast<GtAdhocObject**>(adhoc_stack_pop(f));
    GtAdhocObject* value = slot ? *slot : nullptr;
    if (value == nullptr) gt_assert_fail("HObject");
    bool truth = readable_to_bool(value);
    if (truth) {
        adhoc_jump(f, instr->operands[0].u);
        GtAdhocObject* result = nullptr;
        gt_value_new_bool(&result, 1);
        adhoc_stack_push(f, &result);
        gt_holder_release(&result);
    }
}
// Rewritten EBOOT BINARY_ASSIGN_OPERATOR handler copies the target holder from
// the stack block; the shared h_binary_assign_operator.c passes &args (the
// address of the block pointer) to gt_holder_copy, which treated the block
// pointer as an object and crashed on the null vtable slot. Use the actual
// block start and keep target_holder alive across assign_copy.
void readable_exec_binary_assign_operator(GtAdhocInstr* instr, GtAdhocThread* f) {
    u32* args = static_cast<u32*>(adhoc_stack_peek(f, 2));
    GtAdhocObject* target_holder = nullptr;
    gt_holder_copy_272abc(&target_holder, args);
    GtAdhocObject* target = target_holder;
    if (target == nullptr) {
        gt_assert_fail("HObject");
        if (target_holder) gt_holder_release(&target_holder);
        return;
    }
    gfn<GtFn_GtAdhocValueVtbl_assign_copy>(vtblp(target)->assign_copy)(target, args);
    GtAdhocObject* result = nullptr;
    gt_operator_eval(reinterpret_cast<u32*>(&result), &instr->operands[0].sym, 2, args);
    gfn<GtFn_GtAdhocValueVtbl_assign_from>(vtblp(target_holder)->assign_from)(target_holder, reinterpret_cast<u32*>(&result));
    adhoc_stack_push(f, reinterpret_cast<u32*>(&result));
    gt_holder_release(&result);
    gt_holder_release(&target_holder);
}

void readable_exec_list_assign(GtAdhocInstr* instr, GtAdhocThread* f) {
    u32 count = instr->operands[0].u;
    u8 has_rest = static_cast<u8>(instr->operands[1].u);
    u32* targets = count ? static_cast<u32*>(adhoc_stack_peek(f, count)) : nullptr;
    u32* source_slot = static_cast<u32*>(adhoc_stack_pop(f));
    GtAdhocObject* source = source_slot ? gp<GtAdhocObject>(*source_slot) : nullptr;
    if (source == nullptr) gt_assert_fail("HObject");
    GtAdhocObject* source_val = nullptr;
    bool is_array = source && source->vtbl && vtblp(source)->has_array && gfn<GtFn_GtAdhocValueVtbl_has_array>(vtblp(source)->has_array)(source);
    if (is_array) {
        gt_obj_retain(source);
        source_val = source;
    } else {
        gt_array_holder_new(reinterpret_cast<u32*>(&source_val), 1);
        gfn<GtFn_GtAdhocValueVtbl_array_set>(vtblp(source_val)->array_set)(source_val, 0, reinterpret_cast<u32*>(&source));
    }
    u32 src_count = is_array ? gfn<GtFn_GtAdhocValueVtbl_array_count>(vtblp(source_val)->array_count)(source_val) : 1;
    auto item_at = [&](u32 i) -> GtAdhocObject* {
        if (!is_array) return i == 0 ? source : nullptr;
        GtAdhocObject* tmp = nullptr;
        gfn<GtFn_GtAdhocValueVtbl_array_get>(vtblp(source_val)->array_get)(reinterpret_cast<u32*>(&tmp), source_val, i);
        return tmp;
    };
    auto assign_target = [&](u32 i, GtAdhocObject* val) {
        if (i >= count || !targets) return;
        GtAdhocObject* target = gp<GtAdhocObject>(targets[i]);
        if (!target || !target->vtbl || !vtblp(target)->assign_from) return;
        GtAdhocObject* slotval = val;
        gfn<GtFn_GtAdhocValueVtbl_assign_from>(vtblp(target)->assign_from)(target, reinterpret_cast<u32*>(&slotval));
    };
    if (src_count >= count && count > 0) {
        for (u32 i = 0; i + 1 < count; ++i) {
            GtAdhocObject* v = item_at(i);
            assign_target(i, v);
            if (is_array && v) gt_obj_release(v);
        }
        if (has_rest) {
            u32 rest_count = src_count - (count - 1);
            GtAdhocObject* rest = nullptr;
            gt_array_holder_new(reinterpret_cast<u32*>(&rest), rest_count);
            for (u32 i = 0; i < rest_count; ++i) {
                GtAdhocObject* v = item_at(count - 1 + i);
                gfn<GtFn_GtAdhocValueVtbl_array_set>(vtblp(rest)->array_set)(rest, i, reinterpret_cast<u32*>(&v));
                if (is_array && v) gt_obj_release(v);
            }
            assign_target(count - 1, rest);
            if (rest) gt_obj_release(rest);
        } else {
            GtAdhocObject* v = item_at(count - 1);
            assign_target(count - 1, v);
            if (is_array && v) gt_obj_release(v);
        }
    } else if (count > 0) {
        for (u32 i = 0; i < src_count && i < count; ++i) {
            GtAdhocObject* v = item_at(i);
            assign_target(i, v);
            if (is_array && v) gt_obj_release(v);
        }
        for (u32 i = src_count; i + 1 < count; ++i) assign_target(i, nullptr);
        if (has_rest) {
            GtAdhocObject* rest = nullptr;
            gt_array_holder_new_empty(reinterpret_cast<u32*>(&rest));
            assign_target(count - 1, rest);
            if (rest) gt_obj_release(rest);
        } else {
            assign_target(count - 1, nullptr);
        }
    }
    adhoc_stack_push(f, reinterpret_cast<u32*>(&source_val));
    if (source_val) gt_obj_release(source_val);
}
void readable_exec_unary_assign_operator(GtAdhocInstr* instr, GtAdhocThread* f) {
    u32* target_slot = static_cast<u32*>(adhoc_stack_pop(f));
    GtAdhocObject* target = target_slot ? gp<GtAdhocObject>(*target_slot) : nullptr;
    if (!target || !target->vtbl) {
        readable_raise("BAD_ASSIGN", "unary assignment on nil", -1, -1, "");
    }
    GtAdhocSymbol* sym = gp<GtAdhocSymbol>(instr->operands[0].sym);
    GtAdhocString* sym_text = sym ? gp<GtAdhocString>(sym->text) : nullptr;
    std::string op = sym_text ? std::string(reinterpret_cast<const char*>(sym_text), GT_STRING_LEN(sym_text)) : std::string();
    GtAdhocObject* old = nullptr;
    if (vtblp(target)->assign_copy) gfn<GtFn_GtAdhocValueVtbl_assign_copy>(vtblp(target)->assign_copy)(target, reinterpret_cast<u32*>(&old));
    if (op == "__pre_incr__" || op == "__post_incr__" || op == "__pre_decr__" || op == "__post_decr__") {
        s64 base = 0;
        if (old && vtblp(old) ==&gt_value_int_vtable_004b4578) base = static_cast<s32>(reinterpret_cast<GtAdhocValue*>(old)->value_14);
        else if (old && vtblp(old) ==&gt_value_bool_vtable_004b8c00) base = reinterpret_cast<GtAdhocBoolValue*>(old)->value_14 ? 1 : 0;
        else if (old && old->vtbl && vtblp(old)->to_int) base = gfn<GtFn_GtAdhocValueVtbl_to_int>(vtblp(old)->to_int)(old);
        s64 nv = base + (op == "__pre_decr__" || op == "__post_decr__" ? -1 : 1);
        GtAdhocObject* new_obj = nullptr;
        gt_value_new_int(reinterpret_cast<u32*>(&new_obj), static_cast<u32>(static_cast<s32>(nv)));
        if (vtblp(target)->assign_from) gfn<GtFn_GtAdhocValueVtbl_assign_from>(vtblp(target)->assign_from)(target, reinterpret_cast<u32*>(&new_obj));
        bool post = op == "__post_incr__" || op == "__post_decr__";
        GtAdhocObject* pushed = post ? old : new_obj;
        if (pushed) {
            adhoc_stack_push(f, reinterpret_cast<u32*>(&pushed));
        } else {
            GtAdhocObject* nil = nullptr;
            adhoc_stack_push(f, reinterpret_cast<u32*>(&nil));
        }
        if (old) gt_holder_release(&old);
        if (new_obj) gt_holder_release(&new_obj);
        return;
    }
    if (!old) {
        readable_raise("BAD_OPERATOR", std::string("operator ") + op + " is not defined for nil", -1, -1, "");
        return;
    }
    GtAdhocObject* result = nullptr;
    u32 op_slot = gslot(sym);
    GtAdhocObject* old_slot_val = old;
    gt_operator_eval(reinterpret_cast<u32*>(&result), &op_slot, 1, reinterpret_cast<u32*>(&old_slot_val));
    if (result && vtblp(target)->assign_from) gfn<GtFn_GtAdhocValueVtbl_assign_from>(vtblp(target)->assign_from)(target, reinterpret_cast<u32*>(&result));
    if (result) {
        adhoc_stack_push(f, reinterpret_cast<u32*>(&result));
        gt_holder_release(&result);
    } else {
        GtAdhocObject* nil = nullptr;
        adhoc_stack_push(f, reinterpret_cast<u32*>(&nil));
    }
    if (old) gt_holder_release(&old);
}
void readable_exec_source_file(GtAdhocInstr* instr, GtAdhocThread* f) {
    f->field_14 = instr->operands[0].str;
}
void readable_exec_set_state_old(GtAdhocInstr* instr, GtAdhocThread* f) {
    f->state = instr->operands[0].u;
}
void readable_exec_set_state(GtAdhocInstr* instr, GtAdhocThread* f) {
    u32 mode = instr->operands[0].u;
    if (mode == 1u || mode == 2u) {
        void* slot = adhoc_stack_pop(f);
        adhoc_frame_set_result(f, slot);
        auto* v = readable_call_ctxs();
        if (!v->empty()) {
            auto& top = v->back();
            if (top.ctor && top.thread == f && top.depth == f->call_depth) {
                if (top.receiver) gt_holder_assign(&f->result, top.receiver);
                if (top.receiver) gt_obj_release(top.receiver);
                v->pop_back();
            }
        }
        if (!v->empty()) {
            auto& top = v->back();
            if (!top.ctor && top.thread == f && top.depth == f->call_depth) {
                if (top.receiver) gt_obj_release(top.receiver);
                v->pop_back();
            }
        }
    }
    adhoc_frame_set_state(f, mode);
}
void instr_noop_read(GtAdhocInstr*, GtAdhocReader*) {}
void read_bool_const_compat(GtAdhocInstr* instr, GtAdhocReader* reader) { (void)adhoc_read_bool_const(instr, reader); }

void init_ivtables() {
    if (g_ivtbl_ready) return;
    for (int i = 0; i < 67; ++i) {
        g_ivtbl[i] = GtAdhocInstrVtbl{};
        g_ivtbl[i].set_line = gfn_slot(instr_set_line);
        g_ivtbl[i].dispose = gfn_slot(instr_dispose);
        g_ivtbl[i].size = gfn_slot(instr_size);
        g_ivtbl[i].execute = gfn_slot(instr_unsupported_exec);
        g_ivtbl[i].read = gfn_slot(instr_noop_read);
    }
    // Supported opcodes for the first direct-fixture pass. Each entry is added as
    // its rewritten handler/reader pair is linked.
    g_ivtbl[0x0c].execute = gfn_slot(adhoc_exec_int_const);
    g_ivtbl[0x0c].read = gfn_slot(adhoc_read_int_const);
    g_ivtbl[0x24].execute = gfn_slot(adhoc_exec_variable_push);
    g_ivtbl[0x24].read = gfn_slot(adhoc_read_variable_push);
    g_ivtbl[0x26].execute = gfn_slot(adhoc_exec_variable_eval);
    g_ivtbl[0x26].read = gfn_slot(adhoc_read_variable_eval);
    g_ivtbl[0x2c].execute = gfn_slot(adhoc_exec_assign);
    g_ivtbl[0x2c].read = gfn_slot(adhoc_read_assign);
    g_ivtbl[0x39].execute = gfn_slot(adhoc_exec_assign_pop);
    g_ivtbl[0x39].read = gfn_slot(adhoc_read_assign_pop);
    g_ivtbl[0x2b].execute = gfn_slot(adhoc_exec_long_const);
    g_ivtbl[0x2b].read = gfn_slot(adhoc_read_long_const);
    g_ivtbl[0x3a].execute = gfn_slot(adhoc_exec_uint_const);
    g_ivtbl[0x3a].read = gfn_slot(adhoc_read_uint_const);
    g_ivtbl[0x3b].execute = gfn_slot(adhoc_exec_ulong_const);
    g_ivtbl[0x3b].read = gfn_slot(adhoc_read_ulong_const);
    g_ivtbl[0x09].execute = gfn_slot(adhoc_exec_float_const);
    g_ivtbl[0x09].read = gfn_slot(adhoc_read_float_const);
    g_ivtbl[0x3c].execute = gfn_slot(adhoc_exec_double_const);
    g_ivtbl[0x32].execute = gfn_slot(adhoc_exec_array_const);
    g_ivtbl[0x33].execute = gfn_slot(adhoc_exec_array_push);
    g_ivtbl[0x34].execute = gfn_slot(adhoc_exec_map_const);
    g_ivtbl[0x35].execute = gfn_slot(adhoc_exec_map_insert);
    g_ivtbl[0x3e].execute = gfn_slot(adhoc_exec_element_eval);
    g_ivtbl[0x05].execute = gfn_slot(adhoc_exec_binary_operator);
    g_ivtbl[0x36].execute = gfn_slot(adhoc_exec_pop);
    g_ivtbl[0x08].execute = gfn_slot(adhoc_exec_eval);
    g_ivtbl[0x28].execute = gfn_slot(adhoc_exec_function_const);
    g_ivtbl[0x06].execute = gfn_slot(adhoc_exec_call);
    g_ivtbl[0x0d].execute = gfn_slot(adhoc_exec_jump);
    g_ivtbl[0x0e].execute = gfn_slot(readable_exec_jump_if_true);
    g_ivtbl[0x0f].execute = gfn_slot(readable_exec_jump_if_false);
    g_ivtbl[0x12].execute = gfn_slot(adhoc_exec_logical_and_old);
    g_ivtbl[0x13].execute = gfn_slot(adhoc_exec_logical_or_old);
    g_ivtbl[0x3f].execute = gfn_slot(readable_exec_logical_and);
    g_ivtbl[0x40].execute = gfn_slot(readable_exec_logical_or);
    g_ivtbl[0x41].execute = gfn_slot(adhoc_exec_bool_const);
    g_ivtbl[0x17].execute = gfn_slot(adhoc_exec_nop);
    g_ivtbl[0x18].execute = gfn_slot(adhoc_exec_pop_old);
    g_ivtbl[0x20].execute = gfn_slot(adhoc_exec_try_catch);
    g_ivtbl[0x1f].execute = gfn_slot(adhoc_exec_throw);
    g_ivtbl[0x00].execute = gfn_slot(adhoc_exec_array_const_old);
    g_ivtbl[0x02].execute = gfn_slot(readable_attribute_define_handler);
    g_ivtbl[0x25].execute = gfn_slot(adhoc_exec_attribute_eval);
    g_ivtbl[0x07].execute = gfn_slot(readable_class_define_handler);
    g_ivtbl[0x14].execute = gfn_slot(readable_method_define_handler);
    g_ivtbl[0x31].execute = gfn_slot(readable_leave_handler);
    g_ivtbl[0x03].execute = gfn_slot(adhoc_exec_attribute_push);
    g_ivtbl[0x22].execute = gfn_slot(adhoc_exec_unary_operator);
    g_ivtbl[0x21].execute = gfn_slot(readable_exec_unary_assign_operator);
    g_ivtbl[0x04].execute = gfn_slot(readable_exec_binary_assign_operator);
    g_ivtbl[0x0a].execute = gfn_slot(readable_function_define_handler);
    g_ivtbl[0x0b].execute = gfn_slot(readable_import_handler);
    g_ivtbl[0x15].execute = gfn_slot(readable_module_define_handler);
    g_ivtbl[0x1a].execute = gfn_slot(readable_require_handler);
    g_ivtbl[0x1e].execute = gfn_slot(adhoc_exec_string_push);
    g_ivtbl[0x30].execute = gfn_slot(adhoc_exec_symbol_const);
    g_ivtbl[0x2d].execute = gfn_slot(readable_exec_list_assign);
    g_ivtbl[0x3c].read = gfn_slot(adhoc_read_double_const);
    g_ivtbl[0x37].execute = gfn_slot(readable_exec_set_state);
    g_ivtbl[0x37].read = gfn_slot(adhoc_read_set_state);
    g_ivtbl[0x1b].execute = gfn_slot(readable_exec_set_state_old);
    g_ivtbl[0x1b].read = gfn_slot(adhoc_read_set_state_old);
    g_ivtbl[0x27].execute = gfn_slot(readable_exec_source_file);
    g_ivtbl[0x27].read = gfn_slot(adhoc_read_source_file);
    g_ivtbl[0x1d].execute = gfn_slot(adhoc_exec_string_const);
    g_ivtbl[0x1d].read = gfn_slot(adhoc_read_string_const);
    g_ivtbl[0x16].execute = gfn_slot(adhoc_exec_nil_const);
    g_ivtbl[0x16].read = gfn_slot(adhoc_read_nil_const);
    g_ivtbl[0x38].execute = gfn_slot(adhoc_exec_void_const);
    g_ivtbl[0x38].read = gfn_slot(adhoc_read_void_const);
    g_ivtbl[0x00].read = gfn_slot(adhoc_read_array_const_old);
    g_ivtbl[0x01].read = gfn_slot(adhoc_read_assign_old);
    g_ivtbl[0x02].read = gfn_slot(adhoc_read_symbol_operand);
    g_ivtbl[0x03].read = gfn_slot(adhoc_read_attribute_push);
    g_ivtbl[0x04].read = gfn_slot(adhoc_read_binary_assign_operator);
    g_ivtbl[0x05].read = gfn_slot(adhoc_read_binary_operator);
    g_ivtbl[0x06].read = gfn_slot(adhoc_read_call);
    g_ivtbl[0x07].read = gfn_slot(adhoc_read_class_define);
    g_ivtbl[0x08].read = gfn_slot(adhoc_read_eval);
    g_ivtbl[0x09].read = gfn_slot(adhoc_read_float_const);
    g_ivtbl[0x0a].read = gfn_slot(adhoc_read_function_define);
    g_ivtbl[0x0b].read = gfn_slot(adhoc_read_import);
    g_ivtbl[0x0c].read = gfn_slot(adhoc_read_int_const);
    g_ivtbl[0x0d].read = gfn_slot(adhoc_read_jump);
    g_ivtbl[0x0e].read = gfn_slot(adhoc_read_jump_if_true);
    g_ivtbl[0x0f].read = gfn_slot(adhoc_read_jump_if_false);
    g_ivtbl[0x10].read = gfn_slot(adhoc_read_list_assign_old);
    g_ivtbl[0x11].read = gfn_slot(adhoc_read_symbol_operand);
    g_ivtbl[0x12].read = gfn_slot(adhoc_read_logical_and_old);
    g_ivtbl[0x13].read = gfn_slot(adhoc_read_logical_or_old);
    g_ivtbl[0x14].read = gfn_slot(adhoc_read_method_define);
    g_ivtbl[0x15].read = gfn_slot(adhoc_read_module_define);
    g_ivtbl[0x16].read = gfn_slot(adhoc_read_nil_const);
    g_ivtbl[0x17].read = gfn_slot(adhoc_read_nop);
    g_ivtbl[0x18].read = gfn_slot(adhoc_read_pop_old);
    g_ivtbl[0x19].read = gfn_slot(adhoc_read_print);
    g_ivtbl[0x1a].read = gfn_slot(adhoc_read_require);
    g_ivtbl[0x1b].read = gfn_slot(adhoc_read_set_state_old);
    g_ivtbl[0x1c].read = gfn_slot(adhoc_read_symbol_operand);
    g_ivtbl[0x1d].read = gfn_slot(adhoc_read_string_const);
    g_ivtbl[0x1e].read = gfn_slot(adhoc_read_string_push);
    g_ivtbl[0x1f].read = gfn_slot(adhoc_read_throw);
    g_ivtbl[0x20].read = gfn_slot(adhoc_read_try_catch);
    g_ivtbl[0x21].read = gfn_slot(adhoc_read_unary_assign_operator);
    g_ivtbl[0x22].read = gfn_slot(adhoc_read_unary_operator);
    g_ivtbl[0x23].read = gfn_slot(adhoc_read_undef);
    g_ivtbl[0x24].read = gfn_slot(adhoc_read_variable_push);
    g_ivtbl[0x25].read = gfn_slot(adhoc_read_attribute_eval);
    g_ivtbl[0x26].read = gfn_slot(adhoc_read_variable_eval);
    g_ivtbl[0x27].read = gfn_slot(adhoc_read_source_file);
    g_ivtbl[0x28].read = gfn_slot(adhoc_read_function_const);
    g_ivtbl[0x29].read = gfn_slot(adhoc_read_method_const);
    g_ivtbl[0x2a].read = gfn_slot(adhoc_read_map_const_old);
    g_ivtbl[0x2b].read = gfn_slot(adhoc_read_long_const);
    g_ivtbl[0x2c].read = gfn_slot(adhoc_read_assign);
    g_ivtbl[0x2d].read = gfn_slot(adhoc_read_list_assign);
    g_ivtbl[0x2e].read = gfn_slot(adhoc_read_call_old);
    g_ivtbl[0x2f].read = gfn_slot(adhoc_read_object_selector);
    g_ivtbl[0x30].read = gfn_slot(adhoc_read_symbol_const);
    g_ivtbl[0x31].read = gfn_slot(adhoc_read_leave);
    g_ivtbl[0x32].read = gfn_slot(adhoc_read_array_const);
    g_ivtbl[0x33].read = gfn_slot(adhoc_read_array_push);
    g_ivtbl[0x34].read = gfn_slot(adhoc_read_map_const);
    g_ivtbl[0x35].read = gfn_slot(adhoc_read_map_insert);
    g_ivtbl[0x36].read = gfn_slot(adhoc_read_pop);
    g_ivtbl[0x37].read = gfn_slot(adhoc_read_set_state);
    g_ivtbl[0x38].read = gfn_slot(adhoc_read_void_const);
    g_ivtbl[0x39].read = gfn_slot(adhoc_read_assign_pop);
    g_ivtbl[0x3a].read = gfn_slot(adhoc_read_uint_const);
    g_ivtbl[0x3b].read = gfn_slot(adhoc_read_ulong_const);
    g_ivtbl[0x3c].read = gfn_slot(adhoc_read_double_const);
    g_ivtbl[0x3d].read = gfn_slot(adhoc_read_element_push);
    g_ivtbl[0x3e].read = gfn_slot(adhoc_read_element_eval);
    g_ivtbl[0x3f].read = gfn_slot(adhoc_read_logical_and);
    g_ivtbl[0x40].read = gfn_slot(adhoc_read_logical_or);
    g_ivtbl[0x41].read = gfn_slot(read_bool_const_compat);
    g_ivtbl[0x42].read = gfn_slot(adhoc_read_module_constructor);
    g_ivtbl[0x0c].execute = gfn_slot(adhoc_exec_int_const);
    g_ivtbl[0x24].execute = gfn_slot(adhoc_exec_variable_push);
    g_ivtbl[0x26].execute = gfn_slot(adhoc_exec_variable_eval);
    g_ivtbl[0x2c].execute = gfn_slot(adhoc_exec_assign);
    g_ivtbl[0x39].execute = gfn_slot(adhoc_exec_assign_pop);
    g_ivtbl[0x2b].execute = gfn_slot(adhoc_exec_long_const);
    g_ivtbl[0x3a].execute = gfn_slot(adhoc_exec_uint_const);
    g_ivtbl[0x3b].execute = gfn_slot(adhoc_exec_ulong_const);
    g_ivtbl[0x09].execute = gfn_slot(adhoc_exec_float_const);
    g_ivtbl[0x3c].execute = gfn_slot(adhoc_exec_double_const);
    g_ivtbl[0x32].execute = gfn_slot(adhoc_exec_array_const);
    g_ivtbl[0x33].execute = gfn_slot(adhoc_exec_array_push);
    g_ivtbl[0x34].execute = gfn_slot(adhoc_exec_map_const);
    g_ivtbl[0x35].execute = gfn_slot(adhoc_exec_map_insert);
    g_ivtbl[0x3e].execute = gfn_slot(adhoc_exec_element_eval);
    g_ivtbl[0x05].execute = gfn_slot(adhoc_exec_binary_operator);
    g_ivtbl[0x36].execute = gfn_slot(adhoc_exec_pop);
    g_ivtbl[0x08].execute = gfn_slot(adhoc_exec_eval);
    g_ivtbl[0x28].execute = gfn_slot(adhoc_exec_function_const);
    g_ivtbl[0x06].execute = gfn_slot(adhoc_exec_call);
    g_ivtbl[0x0d].execute = gfn_slot(adhoc_exec_jump);
    g_ivtbl[0x0e].execute = gfn_slot(readable_exec_jump_if_true);
    g_ivtbl[0x0f].execute = gfn_slot(readable_exec_jump_if_false);
    g_ivtbl[0x12].execute = gfn_slot(adhoc_exec_logical_and_old);
    g_ivtbl[0x13].execute = gfn_slot(adhoc_exec_logical_or_old);
    g_ivtbl[0x3f].execute = gfn_slot(readable_exec_logical_and);
    g_ivtbl[0x40].execute = gfn_slot(readable_exec_logical_or);
    g_ivtbl[0x41].execute = gfn_slot(adhoc_exec_bool_const);
    g_ivtbl[0x17].execute = gfn_slot(adhoc_exec_nop);
    g_ivtbl[0x18].execute = gfn_slot(adhoc_exec_pop_old);
    g_ivtbl[0x20].execute = gfn_slot(adhoc_exec_try_catch);
    g_ivtbl[0x1f].execute = gfn_slot(adhoc_exec_throw);
    g_ivtbl[0x00].execute = gfn_slot(adhoc_exec_array_const_old);
    g_ivtbl[0x02].execute = gfn_slot(readable_attribute_define_handler);
    g_ivtbl[0x25].execute = gfn_slot(adhoc_exec_attribute_eval);
    g_ivtbl[0x07].execute = gfn_slot(readable_class_define_handler);
    g_ivtbl[0x14].execute = gfn_slot(readable_method_define_handler);
    g_ivtbl[0x31].execute = gfn_slot(readable_leave_handler);
    g_ivtbl[0x03].execute = gfn_slot(adhoc_exec_attribute_push);
    g_ivtbl[0x22].execute = gfn_slot(adhoc_exec_unary_operator);
    g_ivtbl[0x21].execute = gfn_slot(readable_exec_unary_assign_operator);
    g_ivtbl[0x04].execute = gfn_slot(readable_exec_binary_assign_operator);
    g_ivtbl[0x0a].execute = gfn_slot(readable_function_define_handler);
    g_ivtbl[0x0b].execute = gfn_slot(readable_import_handler);
    g_ivtbl[0x15].execute = gfn_slot(readable_module_define_handler);
    g_ivtbl[0x1a].execute = gfn_slot(readable_require_handler);
    g_ivtbl[0x1e].execute = gfn_slot(adhoc_exec_string_push);
    g_ivtbl[0x30].execute = gfn_slot(adhoc_exec_symbol_const);
    g_ivtbl[0x2d].execute = gfn_slot(readable_exec_list_assign);
    g_ivtbl[0x37].execute = gfn_slot(readable_exec_set_state);
    g_ivtbl[0x1d].execute = gfn_slot(adhoc_exec_string_const);
    g_ivtbl[0x16].execute = gfn_slot(adhoc_exec_nil_const);
    g_ivtbl[0x38].execute = gfn_slot(adhoc_exec_void_const);
    g_ivtbl_ready = true;
}

template <int Op>
GtAdhocInstr* make_instr() {
    if (std::getenv("GT_READABLE_DEBUG")) std::fprintf(stderr, "DBG make_instr op=0x%02x\n", Op);
    init_ivtables();
    auto* ins = static_cast<GtAdhocInstr*>(gt_alloc(sizeof(GtAdhocInstr), 4));
    ins->vtbl = gslot(&g_ivtbl[Op]);
    ins->opcode_line = static_cast<u32>(Op);
    return ins;
}
}  // namespace

extern "C" {
#define DEF_CTOR(name, body) void* name body
void* gt_ctor_00(u32) { return make_instr<0x00>(); }
void* gt_ctor_01() { return make_instr<0x01>(); }
void* gt_ctor_02(u32*) { return make_instr<0x02>(); }
void* gt_ctor_03(GtAdhocSymbolVec*) { return make_instr<0x03>(); }
void* gt_ctor_04(u32*) { return make_instr<0x04>(); }
void* gt_ctor_05(u32*) { return make_instr<0x05>(); }
void* gt_ctor_06(u32) { return make_instr<0x06>(); }
void* gt_ctor_07(u32*, GtAdhocSymbolVec*) { return make_instr<0x07>(); }
void* gt_ctor_08() { return make_instr<0x08>(); }
void* gt_ctor_09(float) { return make_instr<0x09>(); }
void* gt_ctor_0a(u32*, u32*) { return make_instr<0x0a>(); }
void* gt_ctor_0b(GtAdhocSymbolVec*, u32*, u32*) { return make_instr<0x0b>(); }
void* gt_ctor_0c(u32) { return make_instr<0x0c>(); }
void* gt_ctor_0d(u32) { return make_instr<0x0d>(); }
void* gt_ctor_0e(u32) { return make_instr<0x0e>(); }
void* gt_ctor_0f(u32) { return make_instr<0x0f>(); }
void* gt_ctor_10(u32) { return make_instr<0x10>(); }
void* gt_ctor_11(u32*) { return make_instr<0x11>(); }
void* gt_ctor_12(u32) { return make_instr<0x12>(); }
void* gt_ctor_13(u32) { return make_instr<0x13>(); }
void* gt_ctor_14(u32*, u32*) { return make_instr<0x14>(); }
void* gt_ctor_15(GtAdhocSymbolVec*) { return make_instr<0x15>(); }
void* gt_ctor_16() { return make_instr<0x16>(); }
void* gt_ctor_17() { return make_instr<0x17>(); }
void* gt_ctor_18() { return make_instr<0x18>(); }
void* gt_ctor_19(u32) { return make_instr<0x19>(); }
void* gt_ctor_1a() { return make_instr<0x1a>(); }
void* gt_ctor_1b(u32) { return make_instr<0x1b>(); }
void* gt_ctor_1c(u32*) { return make_instr<0x1c>(); }
void* gt_ctor_1d(u32*) { return make_instr<0x1d>(); }
void* gt_ctor_1e(u32) { return make_instr<0x1e>(); }
void* gt_ctor_1f() { return make_instr<0x1f>(); }
void* gt_ctor_20(u32) { return make_instr<0x20>(); }
void* gt_ctor_21(u32*) { return make_instr<0x21>(); }
void* gt_ctor_22(u32*) { return make_instr<0x22>(); }
void* gt_ctor_23(GtAdhocSymbolVec*) { return make_instr<0x23>(); }
void* gt_ctor_24(GtAdhocSymbolVec*) { return make_instr<0x24>(); }
void* gt_ctor_25(GtAdhocSymbolVec*) { return make_instr<0x25>(); }
void* gt_ctor_26(GtAdhocSymbolVec*) { return make_instr<0x26>(); }
void* gt_ctor_27(u32*) { return make_instr<0x27>(); }
void* gt_ctor_28(u32*) { return make_instr<0x28>(); }
void* gt_ctor_29(u32*) { return make_instr<0x29>(); }
void* gt_ctor_2a(u32) { return make_instr<0x2a>(); }
void* gt_ctor_2b(u32, u32) { return make_instr<0x2b>(); }
void* gt_ctor_2c() { return make_instr<0x2c>(); }
void* gt_ctor_2d(u32, u32) { return make_instr<0x2d>(); }
void* gt_ctor_2e(u32) { return make_instr<0x2e>(); }
void* gt_ctor_2f() { return make_instr<0x2f>(); }
void* gt_ctor_30(u32*) { return make_instr<0x30>(); }
void* gt_ctor_31(u32, u32) { return make_instr<0x31>(); }
void* gt_ctor_32(u32) { return make_instr<0x32>(); }
void* gt_ctor_33() { return make_instr<0x33>(); }
void* gt_ctor_34() { return make_instr<0x34>(); }
void* gt_ctor_35() { return make_instr<0x35>(); }
void* gt_ctor_36() { return make_instr<0x36>(); }
void* gt_ctor_37(u32) { return make_instr<0x37>(); }
void* gt_ctor_38() { return make_instr<0x38>(); }
void* gt_ctor_39() { return make_instr<0x39>(); }
void* gt_ctor_3a(u32) { return make_instr<0x3a>(); }
void* gt_ctor_3b(u32, u32) { return make_instr<0x3b>(); }
void* gt_ctor_3c(u32, u32) { return make_instr<0x3c>(); }
void* gt_ctor_3d() { return make_instr<0x3d>(); }
void* gt_ctor_3e() { return make_instr<0x3e>(); }
void* gt_ctor_3f(u32) { return make_instr<0x3f>(); }
void* gt_ctor_40(u32) { return make_instr<0x40>(); }
void* gt_ctor_41(u32) { return make_instr<0x41>(); }
void* gt_ctor_42() { return make_instr<0x42>(); }


// Of the game's guard for mods (rewrite/adhoc/script_guard.inc, map_member.inc), which only marked code and the
// game's own maps reach: the runner has neither.
extern const GtAdhocValueVtbl gen_tbl_004b3328 = {}, gen_tbl_004b4798 = {};
void gt_native_script_fault(const char*, u32, const char*, const char*) {}
void gt_native_script_number(char*, u32, double, u32) {}
u32 sceKernelTotalFreeMemSize(void) { return 0; }
void gt_value_new_element_pair(GT_PTR32(GtAdhocObject)*, GT_PTR32(GtAdhocObject)*, GT_PTR32(GtAdhocObject)*) { std::abort(); }
}  // extern "C"

// ---- standalone readable module runner -----------------------------------------
namespace gt::adhoc {

ReadableRunResult run_readable_module(const ReadableRunRequest& request) {
    ReadableRunResult result{};
    g_last_error.clear();
    g_error_flag = 0;
    g_error_code.clear();
    g_error_has_position = false;
    g_error_pc = -1;
    g_error_line = -1;
    g_error_frame.clear();
    init_ivtables();
    readable_clear_global_vars();

    auto init_sym = [](u32* slot) {
        if (*slot == 0) *slot = gslot(intern_symbol("", 0));
    };
    init_sym(&gt_holder_null_symbol_004f2fdc);
    init_sym(&gt_global_symbol_004f3008);
    init_sym(&gt_global_symbol_004f2fe8);
    init_sym(&gt_global_symbol_004f2fe0);
    init_sym(&gt_global_symbol_004f2fc4);
    init_sym(&gt_global_symbol_004f2fc0);
    init_sym(&gt_global_symbol_004f2f9c);
    init_sym(&gt_symbol_004f2fd4);
    // Read module bytes into a COW string for the readable string-stream loader.
    std::ifstream in(request.module_path, std::ios::binary);
    if (!in) {
        result.error_code = "MODULE_NOT_FOUND";
        result.error_message = "cannot open module: " + request.module_path;
        return result;
    }
    std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    GtAdhocString* source = str_alloc(bytes.data(), static_cast<u32>(bytes.size()));
    GtAdhocObject* code_holder = nullptr;
    u32 source_slot = gslot(source);
    adhoc_load_string(nullptr, &code_holder, &source_slot);
    str_release_slot_value(source);
    if (code_holder == nullptr) {
        result.error_code = "LOAD_FAILED";
        result.error_message = g_last_error.empty() ? "readable loader rejected module" : g_last_error;
        return result;
    }
    auto* code = reinterpret_cast<GtAdhocCode*>(code_holder);
    GtAdhocObject* thread_obj = nullptr;
    adhoc_thread_new(&thread_obj);
    g_readable_error_thread = reinterpret_cast<GtAdhocThread*>(thread_obj);
    if (thread_obj == nullptr) {
        result.error_code = "THREAD_FAILED";
        result.error_message = "readable thread construction failed";
        return result;
    }
    auto* thread = reinterpret_cast<GtAdhocThread*>(thread_obj);
    GtAdhocCode* selected = code;
    if (!request.entry.empty()) {
        selected = nullptr;
        GtAdhocInst* inst = gp<GtAdhocInst>(code->inst);
        u32* ibegin = inst ? gp<u32>(inst->instr_begin) : nullptr;
        u32* iend = inst ? gp<u32>(inst->instr_end) : nullptr;
        for (u32* p = ibegin; p && p < iend; ++p) {
            GtAdhocInstr* ins = gp<GtAdhocInstr>(*p);
            if (!ins) continue;
            u32 op = ins->opcode_line & 0xFFu;
            if (op == 0x0a || op == 0x14) {
                GtAdhocSymbol* sym = gp<GtAdhocSymbol>(ins->operands[0].sym);
                GtAdhocString* st = sym ? gp<GtAdhocString>(sym->text) : nullptr;
                if (st && GT_STRING_LEN(st) == request.entry.size() &&
                    std::memcmp(reinterpret_cast<const char*>(st), request.entry.data(), request.entry.size()) == 0) {
                    selected = gp<GtAdhocCode>(ins->operands[1].code);
                    break;
                }
            }
        }
        if (selected == nullptr) {
            result.error_code = "ENTRY_NOT_FOUND";
            result.error_message = request.entry;
            gt_holder_release(&thread_obj);
            return result;
        }
    }
    // Convert fixture HValue arguments (gtts_bridge layout) to readable value objects.
    std::vector<GtAdhocObject*> readable_argv;
    if (request.argc > 0 && request.argv_values != nullptr) {
        const auto* hv = static_cast<const gtts_adhoc::HValue*>(request.argv_values);
        for (int i = 0; i < request.argc; ++i) {
            GtAdhocObject* obj = nullptr;
            if (hv[i].tag == gtts_adhoc::HV_INT) {
                GtAdhocObject* holder = nullptr;
                gt_value_new_int(&holder, static_cast<u32>(hv[i].bits));
                readable_argv.push_back(holder);
            } else if (hv[i].tag == gtts_adhoc::HV_BOOL) {
                GtAdhocObject* holder = nullptr;
                gt_value_new_bool(&holder, hv[i].bits ? 1 : 0);
                readable_argv.push_back(holder);
            } else if (hv[i].tag == gtts_adhoc::HV_LONG) {
                auto* obj2 = static_cast<GtAdhocValue*>(gt_alloc(sizeof(GtAdhocLongValue), 8));
                gt_hvalue_base_ctor(obj2);
                obj2->base.vtbl = gslot(&gt_value_long_vtable_004b4688);
                auto* lv = reinterpret_cast<GtAdhocLongValue*>(obj2);
                lv->lo_18 = static_cast<u32>(hv[i].bits);
                lv->hi_1c = static_cast<u32>(hv[i].bits >> 32);
                GtAdhocObject* oh = reinterpret_cast<GtAdhocObject*>(obj2);
                gt_holder_copy(&obj, &oh);
                readable_argv.push_back(obj);
            } else if (hv[i].tag == gtts_adhoc::HV_STRING || hv[i].tag == gtts_adhoc::HV_SYMBOL) {
                GtAdhocString* s = str_alloc(hv[i].string_ptr, hv[i].string_len);
                GtAdhocObject* holder = nullptr;
                gt_value_symbol_from_string(&holder, &s);
                str_release_slot_value(s);
                readable_argv.push_back(holder);
            } else {
                readable_argv.push_back(nullptr);
            }
            (void)obj;
        }
    }
    std::vector<u32> readable_arg_slots(readable_argv.size());
    for (size_t i = 0; i < readable_argv.size(); ++i) readable_arg_slots[i] = gslot(readable_argv[i]);
    GtAdhocCode* code_slot = selected;
    adhoc_call_code(thread, reinterpret_cast<u32*>(&code_slot), &thread->result, static_cast<s32>(readable_argv.size()),
                    readable_arg_slots.empty() ? nullptr : readable_arg_slots.data());
    for (auto* a : readable_argv) { u32 slot = gslot(a); gt_holder_release(&slot); }
    u32 state = 0;
    if (setjmp(g_recover_jmp) == 0) {
        g_recover_active = true;
        for (int i = 0; i < 64; ++i) {
            state = adhoc_thread_run(thread, 0);
            if (g_error_flag) break;
            if (state != 2) break; // 2 = yielded; resume until done/error in standalone fixtures
        }
        g_recover_active = false;
    } else {
        g_recover_active = false;
        state = 0;
    }
    if (g_error_flag || thread->exception != 0) {
        result.error_code = g_error_code.empty() ? "VM_ERROR" : g_error_code;
        result.error_message = g_last_error.empty() ? "readable VM error" : g_last_error;
        if (g_error_has_position) {
            result.has_error_position = true;
            result.error_pc = g_error_pc;
            result.error_line = g_error_line;
            result.error_frame = g_error_frame;
        }
        g_readable_error_thread = nullptr;
        return result;
    }
    g_readable_error_thread = nullptr;
    // Convert thread result (holder slot f->result) into canonical trace Value JSON.
    auto value_to_json = [&](auto&& self, GtAdhocObject* obj) -> std::string {
        if (obj == nullptr) return "{\"t\":\"nil\"}";
        const GtAdhocValueVtbl* vt = vtblp(obj);
        if (vt == &gt_value_int_vtable_004b4578) {
            char b[64];
            std::snprintf(b, sizeof(b), "{\"t\":\"num\",\"kind\":\"int\",\"bits\":\"0x%08x\"}",
                          static_cast<unsigned>(reinterpret_cast<GtAdhocValue*>(obj)->value_14));
            return b;
        }
        if (vt == &gt_value_bool_vtable_004b8c00) {
            return std::string("{\"t\":\"bool\",\"v\":") +
                   (reinterpret_cast<GtAdhocBoolValue*>(obj)->value_14 ? "true" : "false") + "}";
        }
        if (vt == &gt_value_float_vtable_004b7f20) {
            float f = reinterpret_cast<GtAdhocFloatValue*>(obj)->value_14;
            uint32_t bits = 0;
            std::memcpy(&bits, &f, 4);
            char b[64];
            std::snprintf(b, sizeof(b), "{\"t\":\"num\",\"kind\":\"float\",\"bits\":\"0x%08x\"}", bits);
            return b;
        }
        if (vt == &g_vt_double) {
            auto* dv = reinterpret_cast<GtAdhocLongValue*>(obj);
            uint64_t v = (uint64_t(dv->hi_1c) << 32) | dv->lo_18;
            char b[64];
            std::snprintf(b, sizeof(b), "{\"t\":\"num\",\"kind\":\"double\",\"bits\":\"0x%016llx\"}",
                          static_cast<unsigned long long>(v));
            return b;
        }
        if (vt == &gt_value_long_vtable_004b4688) {
            auto* lv = reinterpret_cast<GtAdhocLongValue*>(obj);
            uint64_t v = (uint64_t(lv->hi_1c) << 32) | lv->lo_18;
            char b[64];
            std::snprintf(b, sizeof(b), "{\"t\":\"num\",\"kind\":\"long\",\"bits\":\"0x%016llx\"}",
                          static_cast<unsigned long long>(v));
            return b;
        }
        if (vt == &g_vt_hstring) {
            auto* sv = reinterpret_cast<GtAdhocSymbolObject*>(obj);
            GtAdhocSymbol* sym = gp<GtAdhocSymbol>(sv->symbol);
            GtAdhocString* st = sym ? gp<GtAdhocString>(sym->text) : nullptr;
            std::string text = st ? std::string(reinterpret_cast<const char*>(st), GT_STRING_LEN(st)) : std::string();
            std::string esc;
            for (char c : text) { if (c == '"' || c == '\\') esc.push_back('\\'); esc.push_back(c); }
            return "{\"t\":\"string\",\"v\":\"" + esc + "\"}";
        }
        if (vt == &g_vt_void) {
            return "{\"t\":\"void\"}";
        }
        if (vt == &gt_value_vtable_004b2b88) {
            auto* sv = reinterpret_cast<GtAdhocSymbolObject*>(obj);
            GtAdhocSymbol* sym = gp<GtAdhocSymbol>(sv->symbol);
            GtAdhocString* st = sym ? gp<GtAdhocString>(sym->text) : nullptr;
            std::string text = st ? std::string(reinterpret_cast<const char*>(st), GT_STRING_LEN(st)) : std::string();
            std::string esc;
            for (char c : text) { if (c == '"' || c == '\\') esc.push_back('\\'); esc.push_back(c); }
            const char* tag = "symbol";
            return std::string("{\"t\":\"") + tag + "\",\"v\":\"" + esc + "\"}";
        }
        return "{\"t\":\"ref\",\"id\":\"o1\"}";
    };
    GtAdhocObject* result_obj = gp<GtAdhocObject>(thread->result);
    GtAdhocValueStack* stack = gp<GtAdhocValueStack>(thread->stack);
    if (state == 1 && stack != nullptr && stack->top > 0) {
        u32* items = gp<u32>(stack->items);
        result_obj = items ? gp<GtAdhocObject>(items[stack->top - 1]) : nullptr;
    }
    std::string value_json = value_to_json(value_to_json, result_obj);
    std::string state_name = (state == 1 || state == 0) ? "done" : (state == 2 ? "yield" : "error");
    result.ok = true;
    result.json = std::string("{\"ok\":true,\"state\":\"") + state_name + "\",\"result\":" + value_json +
                  ",\"nativeCalls\":[],\"error\":null}";
    gt_holder_release(&thread->result);
    gt_holder_release(&thread_obj);
    gt_holder_release(&code_holder);
    return result;
}

}  // namespace gt::adhoc
