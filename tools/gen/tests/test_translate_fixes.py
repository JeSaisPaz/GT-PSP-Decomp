import os
import tempfile
import unittest

from tools.gen import check as checkmod
from tools.gen import generate as genmod
from tools.gen import inputs as inp
from tools.gen import land as landmod


class TestTranslateFixes(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.inputs = inp.Inputs()
        cls.gen = genmod.Generator(cls.inputs)

    def test_integer_field_arithmetic_stays_in_bytes(self):
        # Ghidra: `*(int *)(param_1 + 0xd8) + param_4 * 0x200 + 0x80` (0x2f9a58) and the stream cursor
        # `param_2[5] = param_2[5] + 1` (0x35c65c) are int arithmetic: a member later retyped as a struct
        # pointer must not scale them by 4
        r = self.gen.generate_one(0x002f9a58, 'unit_bytes', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('(value4 * 0x200)) + 0x80)', r.src)
        self.assertNotIn('* 0x200) * 4)', r.src)
        r = self.gen.generate_one(0x0035c65c, 'unit_bytes', prefix='gen')
        self.assertIn('->ptr_14) + 1)', r.src)
        self.assertNotIn('(offset * 4)', r.src)

    def test_loop_carried_local_not_split(self):
        # 0x1dc768 counts down from 3: the in-loop `x = x - 1` feeds the next iteration's `x != 0`, so the
        # pre-loop value and the decrement must stay one local (split, the loop never ends)
        r = self.gen.generate_one(0x001dc768, 'unit_loopc', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('word = object_ptr != 0;', r.src)
        self.assertIn('object_ptr = ((void *) object_ptr) + (-1);', r.src)
        self.assertNotIn('data_ptr', r.src)

    def test_float_arrayref_not_wrapped_in_GenBitsF32(self):
        r = self.gen.generate_one(0x001187c4, 'unit_farr', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertNotIn('GenBitsF32((u32) ((float *)', r.src)

    def test_code_address_values_are_relocated_addresses(self):
        # 0x17f8 passes fn_str_eventtrace_001605c4 (a function the original computes with lui+addiu):
        # a u32 data symbol would pass the function's first instruction word instead.
        r = self.gen.generate_one(0x000017f8, 'unit_caddr', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('gt_u32_from_ptr((const void *) gen_func_001605c4)', r.src)
        self.assertNotIn('gen_data_001605c4', r.src)
        # FUN_ values were ELF literals (0x1b7440) the loader never moves
        r = self.gen.generate_one(0x001ba4bc, 'unit_caddr', prefix='gen')
        self.assertIn('gt_u32_from_ptr((const void *) gen_func_001b7440)', r.src)
        self.assertNotIn(', 0x1b7440)', r.src)
        # Ghidra's duplicate name fn_str_groupname_00227a74 is the entry at 0x227d50 here
        r = self.gen.generate_one(0x00216edc, 'unit_caddr', prefix='gen')
        self.assertIn('gen_func_00227d50', r.src)
        self.assertNotIn('00227a74', r.src)
        # &DAT_000012f0 has no relocation: the memset size stays the number 0x12f0
        r = self.gen.generate_one(0x00356344, 'unit_caddr', prefix='gen')
        self.assertIn('0x12f0', r.src)
        self.assertNotIn('gen_func_000012f0', r.src)

    def test_tail_call_keeps_delay_slot_argument(self):
        # 0x1c0808: j 0x350fb8; li a0,0x71 -- the callee gets 0x71, not 0
        r = self.gen.generate_one(0x001c0808, 'unit_tail', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('gen_tailcallee_001c0808_00350fb8(113u)', r.src)
        # 0x329be8: j 0x329bd8; li a0,6 -- Ghidra's (void) target signature is extended
        r = self.gen.generate_one(0x00329be8, 'unit_tail', prefix='gen')
        self.assertIn('gen_tailcallee_00329be8_00329bd8(6u)', r.src)
        self.assertIn('extern u32 gen_tailcallee_00329be8_00329bd8(u32 value1);', r.externs)
        # 0x1c08ac: j 0x1c0810; sw a1,0x184(a0) -- the store happens before the call
        r = self.gen.generate_one(0x001c08ac, 'unit_tail', prefix='gen')
        self.assertIn('value->f_184 = (u32) value2;', r.src)
        self.assertLess(r.src.index('value->f_184'), r.src.index('gen_tailcallee_001c08ac_001c0810('))

    def test_tail_call_load_through_void_ptr_param(self):
        # 0x344840: j 0x331fd8; lw a1,0(a1) -- the target's signature types a1 `void *`; the load
        # through it needs a struct pointer (psp-gcc: dereferencing 'void *' pointer)
        r = self.gen.generate_one(0x00344840, 'unit_tailvp', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('GenTailObj_00344840 *value2', r.src)
        self.assertIn('(value, value2->f_0)', r.src)
        self._assert_compiles('unit_tailvp', [0x00344840])

    def test_tail_thunk_folds_setup_words(self):
        # static init/fini: li a0,1 | move a0,zero; j 0x1090; ori a1,zero,0xffff (Ghidra inlined 0x1090)
        r = self.gen.generate_one(0x0000116c, 'unit_tail2', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertEqual(r.name, 'gen_tail_0000116c')
        self.assertIn('gen_tailcallee_0000116c_00001090(1u, 65535u)', r.src)
        r = self.gen.generate_one(0x00001178, 'unit_tail2', prefix='gen')
        self.assertIn('gen_tailcallee_00001178_00001090(0u, 65535u)', r.src)
        # global loaded into a0: lui v0,0; j 0x4d54; lw a0,0x63fc(v0), relocated against the data
        # segment (0x4d8500): the word at 0x4de8fc
        r = self.gen.generate_one(0x00004e54, 'unit_tail2', prefix='gen')
        self.assertIn('gen_tailcallee_00004e54_00004d54(gen_ptr_004de8fc)', r.src)
        self.assertIn('extern void *gen_ptr_004de8fc;', r.externs)
        # register shuffle + field load: move a2,a1; move a1,a0; j 0x5d2c0; lw a0,8(a2)
        r = self.gen.generate_one(0x0005d528, 'unit_tail2', prefix='gen')
        self.assertIn('gen_tailcallee_0005d528_0005d2c0(value2->f_8, value, value2)', r.src)
        # lui+addiu address, and a word loaded through it: lui a0; addiu a0,a0,N; j; lw a1,8(a0)
        r = self.gen.generate_one(0x00167a28, 'unit_tail2', prefix='gen')
        self.assertIn('gen_tailcallee_00167a28_003e5b60(gen_arru8_00572a34, gen_data_00572a3c)', r.src)
        # vtable store before the base call: lui v0; addiu v0,v0,N; j; sw v0,0(a0)
        r = self.gen.generate_one(0x0032f5ac, 'unit_tail2', prefix='gen')
        self.assertIn('value->f_0 = gt_u32_from_ptr(gen_arru8_004d6860);', r.src)
        self._assert_compiles('unit_tail2', [0x0000116c, 0x00004e54, 0x0005d528, 0x00167a28, 0x0032f5ac])

    def test_ram_artifact_store_targets_stay_lvalues(self):
        # 0xc3c40: Ghidra's uRam004dfb9c is a bss global, an ordinary data symbol (was `0 = 1;`)
        r = self.gen.generate_one(0x000c3c40, 'unit_ram', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('gen_data_004dfb9c = 1;', r.src)
        # uRam00000128 = x follows the assert helper, which returns: the original then stores
        # through the NULL object, with the width of its store (sb here; swc1 at 0x80 in 0x1f2c34)
        r = self.gen.generate_one(0x0017cf94, 'unit_ram', prefix='gen')
        self.assertIn('((u8 *) ((__INTPTR_TYPE__) 0x128))[0] = 4;', r.src)
        r = self.gen.generate_one(0x001f2c34, 'unit_ram', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('((__INTPTR_TYPE__) 0x80))[0] =', r.src)
        self.assertNotRegex(r.src, r'\n\s*0 = ')
        self._assert_compiles('unit_ram', [0x000c3c40, 0x0017cf94, 0x001f2c34])

    def test_uint_abs_float_is_a_bit_test(self):
        # 0x369ef8 (__kernel_sinf): `0x31ffffff < (uint)ABS(x)` is mfc1 + ins x,zero,31,1 on the float's word
        r = self.gen.generate_one(0x00369ef8, 'unit_absbits', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('gt_fpu_bits(', r.src)
        self.assertNotIn('GenAbsF', r.src)

    def test_argmask_pure_float_params_promoted(self):
        r = self.gen.generate_one(0x001121dc, 'unit_farg', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('float ', r.proto)
        self.assertEqual(r.proto.count('float '), 2, r.proto)

    def test_same_folder_callee_no_conflicting_types(self):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder('unit_conflict', [0x00112138, 0x001121d0], topic='unit_conflict', prefix='gen')
            res = checkmod.check_folder('unit_conflict', stage_root=td, jobs=2)
            self.assertEqual(len(res), 2)
            for nm, v in res.items():
                self.assertTrue(v['ok'], f'{nm} failed: {v["messages"]}')

    def test_gen_needs_destroy_pointer_clean_and_signed(self):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder('unit_nd', [0x00176244, 0x00177fec], topic='unit_nd', prefix='gen')
            hdr = open(os.path.join(td, 'unit_nd', 'unit_nd.h')).read()
            self.assertIn('int GenNeedsDestroy(void *block, const void *magic)', hdr)
            self.assertIn('gt_gen_xadd_0035c804', hdr)
            self.assertNotIn('(void *) FUN_0035c804', hdr)
            res = checkmod.check_folder('unit_nd', stage_root=td, jobs=2)
            self.assertTrue(res['fn_str_hvariable_00177fec']['ok'], res['fn_str_hvariable_00177fec']['messages'])

    def test_frame_array_no_static_assert_overflow(self):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder('unit_frm', [0x00215698], topic='unit_frm', prefix='gen')
            res = checkmod.check_folder('unit_frm', stage_root=td, jobs=1)
            for nm, v in res.items():
                self.assertFalse(any('static assertion failed' in m for m in v['messages']), v['messages'])

    def test_promote_global_ptr_in_pointer_add(self):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder('unit_gptr', [0x002d5e74], topic='unit_gptr', prefix='gen')
            res = checkmod.check_folder('unit_gptr', stage_root=td, jobs=1)
            self.assertEqual(len(res), 1)
            for nm, v in res.items():
                self.assertTrue(v['ok'], f'{nm} failed: {v["messages"]}')

    def test_land_skips_empty_folder(self):
        with tempfile.TemporaryDirectory() as td:
            st = os.path.join(td, 'stage')
            rw = os.path.join(td, 'rewrite')
            os.makedirs(os.path.join(st, 'empty_fld'))
            os.makedirs(rw)
            with open(os.path.join(st, 'empty_fld', 'empty_fld.h'), 'w') as f:
                f.write('/* empty */\n')
            with open(os.path.join(st, 'empty_fld.manifest.json'), 'w') as f:
                f.write('{"folder": "empty_fld", "functions": [{"addr": "0x00000001", "name": "f", "status": "generated", "compile_clean": false}]}\n')
            landmod.land('empty_fld', stage_root=st, rewrite_root=rw)
            self.assertFalse(os.path.exists(os.path.join(rw, 'empty_fld')))

    def _assert_compiles(self, name, addrs):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder(name, addrs, topic=name, prefix='gen')
            res = checkmod.check_folder(name, stage_root=td, jobs=min(2, len(addrs)))
            self.assertEqual(len(res), len(addrs), f'{name}: expected {len(addrs)} generated, got {list(res)}')
            for nm, v in res.items():
                self.assertTrue(v['ok'], f'{nm} failed: {v["messages"]}')

    def test_trap_builtin_lowers_to_GenTrap(self):
        self._assert_compiles('unit_trap', [0x002e9010])

    def test_unsigned_hints_do_not_clobber_vtable_fnptr(self):
        self._assert_compiles('unit_vfn', [0x003d40d4, 0x003dd7c8])

    def test_void_ptr_global_deref_casts_to_u32_ptr(self):
        self._assert_compiles('unit_gvd', [0x0034f58c])

    def test_vtable_and_ptr_store_into_s32_field_promoted(self):
        self._assert_compiles('unit_vts', [0x00106188])

    def test_base_ptr_promoted_in_scaled_index_cast(self):
        self._assert_compiles('unit_bidx', [0x00112098])

    def test_ptr_return_alias_for_extern_cast_to_ptr(self):
        self._assert_compiles('unit_pret', [0x0012e248])

    def test_ptr_vs_ptr_u32_compare_and_deref_ptr_add(self):
        self._assert_compiles('unit_pcmp', [0x001ac2f0, 0x001e1a1c])

    def test_extern_u8_return_cast_to_ptr_promoted(self):
        self._assert_compiles('unit_u8ret', [0x001024d8])

    def test_symmetric_scaled_add_struct_field_base_ptr(self):
        self._assert_compiles('unit_symadd', [0x000f6efc])

    def test_assign_ptr_add_promotes_base_param(self):
        self._assert_compiles('unit_aptr', [0x0010cd2c])

    def test_frame_slot_ptr_and_ptr_array_casts(self):
        self._assert_compiles('unit_fslot', [0x00172a84])
        r = self.gen.generate_one(0x00109050, 'unit_fslot2', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('((void **) frame.slot_34)[1]', r.src)

    def test_ptr_sentinel_compare_and_reassoc_diff(self):
        self._assert_compiles('unit_psent', [0x000f9fe0])
        r = self.gen.generate_one(0x0011df70, 'unit_psent2', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertNotIn('((u32) node_ptr) != (-1)', r.src)
        self.assertIn('(__INTPTR_TYPE__)', r.src)

    def test_indirect_call_cast_deref_and_arrayref(self):
        self._assert_compiles('unit_icall', [0x000676f0, 0x000996b8])

    def test_vtable_struct_not_embedded_by_value(self):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder('unit_vtemb', [0x00342aa0, 0x00307630, 0x00253ee0], topic='unit_vtemb', prefix='gen')
            res = checkmod.check_folder('unit_vtemb', stage_root=td, jobs=3)
            for nm, v in res.items():
                self.assertFalse(any('static assertion failed' in m for m in v['messages']), f'{nm}: {v["messages"]}')

    def test_subword_frame_slot_not_promoted_to_ptr(self):
        with tempfile.TemporaryDirectory() as td:
            g = genmod.Generator(self.inputs, stage_root=td)
            g.folder('unit_subfrm', [0x003c25f4], topic='unit_subfrm', prefix='gen')
            res = checkmod.check_folder('unit_subfrm', stage_root=td, jobs=1)
            for nm, v in res.items():
                self.assertFalse(any('static assertion failed' in m for m in v['messages']), f'{nm}: {v["messages"]}')

    def test_pmf_fn_ptr_assign_compiles(self):
        self._assert_compiles('unit_pmf', [0x00388a4c, 0x00388bd4])

    def test_pmf_jumptable_fn_ptr_assign_compiles(self):
        self._assert_compiles('unit_pmfjt', [0x000f33ec])

    def test_p2r8_void_ptr_extern_arrayref(self):
        self._assert_compiles('unit_p2r8_gptr', [0x0031b12c, 0x0031cc48, 0x0032737c])

    def test_p2r8_recursive_self_call_ptr_args(self):
        self._assert_compiles('unit_p2r8_self', [0x001b69e4, 0x00319eb4])

    def test_p2r8_apply_field_aliases_before_emit(self):
        self._assert_compiles('unit_p2r8_alias', [0x001ca23c, 0x00250a58])

    def test_p2r8_xadd_0035c804_mixed_local_split(self):
        self._assert_compiles('unit_p2r8_xadd', [0x001afa9c, 0x0017b89c, 0x00176244])

    def test_p2r8_vtable_scalar_mixed_local_split(self):
        self._assert_compiles('unit_p2r8_vtsplit', [0x00170618, 0x00171c10, 0x0012d0a0])

    def test_p2r8_frame_slot_ptr_diff_and_lvalue_field(self):
        self._assert_compiles('unit_p2r8_frm', [0x001ad4f0, 0x000f642c, 0x001130e0])

    def test_p2r8_ptr_diff_reassoc(self):
        self._assert_compiles('unit_p2r8_pdiff', [0x0010c1f0])

    def test_p2r9_frame_array_rhs_and_refcount_inc(self):
        self._assert_compiles('unit_p2r9_fref', [0x000fad3c, 0x0010dd88, 0x001b9694])

    def test_p2r9_xadd_0035c804_two_stmt_if(self):
        self._assert_compiles('unit_p2r9_xadd2', [0x001af1f0, 0x001723c0, 0x00183dc0])

    def test_vt_load_kept_when_local_still_read(self):
        # 0x00034380: `else { iVar4 = *local_58; } pcVar6 = *(code **)(iVar4 + 0xa0);` -- the
        # vtable read is not a call, so the local stays live and its load must be emitted.
        r = self.gen.generate_one(0x00034380, 'unit_vtload', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertNotRegex(r.src, r'\(void\) target_ptr;')
        self.assertIn('target_ptr = (void *) frame.slot_58->voidptr_0;', r.src)

    def test_subword_parameter_narrowed_in_callee(self):
        from tools.gen import subword_args as sw
        # 0x1647d8: andi s1,a1,0xff -- the EBOOT callee narrows, so its callers pass dirty upper bits
        r = self.gen.generate_one(0x001647d8, 'unit_sub', prefix='gen')
        self.assertEqual(r.status, 'generated', r.reason)
        self.assertIn('u8 value2 = (u8) value2_word;', r.src)
        self.assertIn(', u32 value2_word);', r.proto)
        orig = sw.Original(self.inputs)
        self.assertEqual(orig.narrowing(0x001fb3e0, 5, 8)[0], 'store8')   # sb a1 + lbu reload
        self.assertIsNone(orig.narrowing(0x00093130, 5, 8)[0])            # slti a1,7 reads the word
        decl = 'void f(T *a,\n       s8 flag);'
        self.assertEqual(sw.narrow_declarations(decl, 'f', [1]), ('void f(T *a,\n       u32 flag_word);', 1))

    def test_float_params_ghidra_floats_first(self):
        from tools.gen import float_params as fp
        # 0x62da4 reads $f12 and $a0; Ghidra's first parameter (typed undefined4) is the float, the second the object
        self.assertEqual(fp.float_arg_count(self.inputs, 0x00062da4), 1)
        self.assertEqual(fp.view_retype(['u32 value', 'void *object2'], 1), {0: 'float value'})
        self.assertIsNone(fp.view_retype(['R3CarHolder *car', 'float speed'], 1))   # same ABI already
        self.assertIsNone(fp.view_retype(['void *object', 'u32 value2'], 1))        # unknown order
        out = fp.edit_definition('void f(u32 value, Obj *o)\n{\n  g(value, o);\n}\n', 'f', {0: 'u32'})
        self.assertIn('void f(float value_float, Obj *o)\n{\n  u32 value = gt_fpu_bits(value_float);', out)
        self.assertTrue(fp.is_float_expr('1.5f', ''))
        self.assertTrue(fp.is_float_expr('speed', 'float speed;'))
        self.assertFalse(fp.is_float_expr('value', 'u32 value;'))

    def test_float_params_live_float_caller_refused(self):
        from tools.gen import float_params as fp
        # 0x21fa3c is `j 0x21f944; lw a0,0x14(a0)`: $f12 is live-in, so value->f_14 is not the float
        thunk = 'u32 gen_tail_0021fa3c(Obj *value, u32 value2)\n{\n  return g(value->f_14, value2);\n}\n'
        self.assertTrue(fp.forwards_live_float(thunk, 0x0021fa3c, self.inputs))
        _, n, wrapped = fp.edit_views(thunk, ['g'], 1)
        self.assertEqual((n, wrapped), (1, ['value->f_14']))
        # 0x62da4 declares its float: its integer copy of the bits may be wrapped
        own = 'void f(float value_float, Obj *o)\n{\n  u32 value = gt_fpu_bits(value_float);\n  g(value, o);\n}\n'
        self.assertFalse(fp.forwards_live_float(own.replace('void f', 'void gen_front_06_00062da4'),
                                                0x00062da4, self.inputs))
        self.assertEqual(fp.edit_views('void h(void)\n{\n  g(0x3f800000, o);\n}\n', ['g'], 1)[2], [])


if __name__ == '__main__':
    unittest.main()
