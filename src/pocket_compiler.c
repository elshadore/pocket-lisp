#include "pocket_internals.h"

PKCompiler pk_cmp_new(PK_CALL type) {
    return (PKCompiler) {
        .atoms = PK_ARRAY_EMPTY,
        .bc = PK_BYTES_EMPTY,
        .type = type,
        .addr = 0,
        .transferred = false,
        .next = NULL,
    };
}

#define pk_cmp_addr(c_) ((c_)->addr)

void pk_cmp_patch_byte(Pocket lisp, PKCompiler *c, pk_u32 addr, pk_u8 byte) {
    if (addr >= c->bc.count) {
        pk_errors(lisp, pk_str("bad byte address"));
    }
    c->bc.e[addr] = byte;
}

void pk_cmp_patch_u16(Pocket lisp, PKCompiler *c, pk_u32 addr, pk_u32 value) {
    if (addr + 2 > c->bc.count) {
        pk_errors(lisp, pk_str("bad byte address"));
    }
    if (value > UINT16_MAX) {
        pk_errors(lisp, pk_str("jump operand exceeds u16 maximum"));
    }
    pk_u16 v = (pk_u16)value;
    c->bc.e[addr + 0] = (pk_u8)(v & 0xFF);
    c->bc.e[addr + 1] = (pk_u8)((v >> 8) & 0xFF);
}

void pk_cmp_push_byte(Pocket lisp, PKCompiler *c, pk_u8 byte) {
    c->addr = c->bc.count;
    pk_bytes_push(lisp, &c->bc, byte, 8);
}

void pk_cmp_push_u16(Pocket lisp, PKCompiler *c, pk_u32 value) {
    if (value > UINT16_MAX) {
        pk_errors(lisp, pk_str("u16 operand too big"));
    }
    pk_u16 v = (pk_u16)value;
    pk_cmp_push_byte(lisp, c, (pk_u8)(v & 0xFF));
    pk_cmp_push_byte(lisp, c, (pk_u8)((v >> 8) & 0xFF));
}

void pk_cmp_push_u32(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 v = (pk_u32)value;
    pk_cmp_push_byte(lisp, c, (pk_u8)(v & 0xFF));
    pk_cmp_push_byte(lisp, c, (pk_u8)((v >> 8) & 0xFF));
    pk_cmp_push_byte(lisp, c, (pk_u8)((v >> 16) & 0xFF));
    pk_cmp_push_byte(lisp, c, (pk_u8)((v >> 24) & 0xFF));
}

void pk_cmp_push_operand(Pocket lisp, PKCompiler *c, pk_u32 value) {
    if (value <= UINT8_MAX) {
        pk_cmp_push_byte(lisp, c, (pk_u8)value);
    } else if (value <= UINT16_MAX) {
        pk_cmp_push_u16(lisp, c, value);
    } else if (value <= UINT32_MAX) {
        pk_cmp_push_u32(lisp, c, value);
    } else {
        pk_errors(lisp, pk_str("cannot accept bytecode values greater than u32"));
    }
}

void pk_cmp_push_any(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_cmp_push_operand(lisp, c, value);
}

void pk_cmp_push_atom(Pocket lisp, PKCompiler *c, PKAtom *atom) {
    for (pk_u32 i = 0; i < c->atoms.count; ++i) {
        PKAtom *cmp = c->atoms.e[i];
        if (pk_atom_eq(lisp, atom, cmp)) {
            c->addr = i;
            return;
        }
    }

    c->addr = c->atoms.count;
    pk_array_push(lisp, &c->atoms, atom, 8);
}

pk_u32 pk_cmp_operand_width(pk_u32 value) {
    if (value <= UINT8_MAX) {
        return 1;
    }
    if (value <= UINT16_MAX) {
        return 2;
    }
    return 4;
}

void pk_cmp_push_op_u8(Pocket lisp, PKCompiler *c, pk_u8 op, pk_u32 value) {
    pk_cmp_push_byte(lisp, c, op);
    pk_cmp_push_byte(lisp, c, (pk_u8)value);
}

void pk_cmp_push_op_u16(Pocket lisp, PKCompiler *c, pk_u8 op, pk_u32 value) {
    pk_cmp_push_byte(lisp, c, op);
    pk_cmp_push_u16(lisp, c, (pk_u16)value);
}

void pk_cmp_push_op_u32(Pocket lisp, PKCompiler *c, pk_u8 op, pk_u32 value) {
    pk_cmp_push_byte(lisp, c, op);
    pk_cmp_push_u32(lisp, c, value);
}

void pk_cmp_push_load(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_LOAD_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_LOAD_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_LOAD_U32, value);
    }
}

void pk_cmp_push_load_number(Pocket lisp, PKCompiler *c, pk_u8 value) {
    pk_cmp_push_op_u8(lisp, c, PK_OP_LOAD_NUMBER_U8, value);
}

void pk_cmp_push_fetch(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_FETCH_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_FETCH_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_FETCH_U32, value);
    }
}

void pk_cmp_push_ffetch(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_FFETCH_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_FFETCH_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_FFETCH_U32, value);
    }
}

void pk_cmp_push_call(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_CALL_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_CALL_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_CALL_U32, value);
    }
}

void pk_cmp_push_jmp_unless(Pocket lisp, PKCompiler *c, pk_u32 value) {
    if (value > UINT16_MAX) {
        pk_errors(lisp, pk_str("jump operand exceeds u16 maximum"));
    }
    pk_cmp_push_byte(lisp, c, PK_OP_JMP_UNLESS);
    pk_cmp_push_u16(lisp, c, value);
}

void pk_cmp_push_jmp_when(Pocket lisp, PKCompiler *c, pk_u32 value) {
    if (value > UINT16_MAX) {
        pk_errors(lisp, pk_str("jump operand exceeds u16 maximum"));
    }
    pk_cmp_push_byte(lisp, c, PK_OP_JMP_WHEN);
    pk_cmp_push_u16(lisp, c, value);
}

void pk_cmp_push_jmp(Pocket lisp, PKCompiler *c, pk_u32 value) {
    if (value > UINT16_MAX) {
        pk_errors(lisp, pk_str("jump operand exceeds u16 maximum"));
    }
    pk_cmp_push_byte(lisp, c, PK_OP_JMP);
    pk_cmp_push_u16(lisp, c, value);
}

void pk_cmp_push_jmp_back(Pocket lisp, PKCompiler *c, pk_u32 value) {
    if (value > UINT16_MAX) {
        pk_errors(lisp, pk_str("jump operand exceeds u16 maximum"));
    }
    pk_cmp_push_byte(lisp, c, PK_OP_JMP_BACK);
    pk_cmp_push_u16(lisp, c, value);
}

void pk_cmp_push_let(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_LET_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_LET_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_LET_U32, value);
    }
}

void pk_cmp_push_flet(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_FLET_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_FLET_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_FLET_U32, value);
    }
}

void pk_cmp_push_make_list(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_MAKE_LIST_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_MAKE_LIST_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_MAKE_LIST_U32, value);
    }
}

void pk_cmp_push_make_list_packed(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_MAKE_LIST_PACKED_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_MAKE_LIST_PACKED_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_MAKE_LIST_PACKED_U32, value);
    }
}

void pk_cmp_push_merge_lists(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_MERGE_LISTS_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_MERGE_LISTS_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_MERGE_LISTS_U32, value);
    }
}

void pk_cmp_push_strcat(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_STRCAT_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_STRCAT_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_STRCAT_U32, value);
    }
}

void pk_cmp_push_dupe(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_DUPE_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_DUPE_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_DUPE_U32, value);
    }
}

void pk_cmp_push_popn(Pocket lisp, PKCompiler *c, pk_u32 value) {
    pk_u32 width = pk_cmp_operand_width(value);
    if (width == 1) {
        pk_cmp_push_op_u8(lisp, c, PK_OP_POPN_U8, value);
    } else if (width == 2) {
        pk_cmp_push_op_u16(lisp, c, PK_OP_POPN_U16, value);
    } else {
        pk_cmp_push_op_u32(lisp, c, PK_OP_POPN_U32, value);
    }
}

void pk_cmp_load_nil(Pocket lisp, PKCompiler *c) {
    pk_cmp_push_byte(lisp, c, PK_OP_LOAD_NIL);
}

void pk_cmp_load_true(Pocket lisp, PKCompiler *c) {
    pk_cmp_push_byte(lisp, c, PK_OP_LOAD_TRUE);
}

void pk_cmp_load(Pocket lisp, PKCompiler *c, PKAtom *atom) {
    if (pk_atom_is_nil(atom)) {
        pk_cmp_load_nil(lisp, c);
        return;
    }
    if (atom->header.type == PK_ATOMTY_TRUE) {
        pk_cmp_load_true(lisp, c);
        return;
    }
    if (pk_atom_is_number(atom)) {
        if (pk_atom_number_is_byte((PKAtomNumber *)atom)) {
            pk_cmp_push_load_number(lisp, c, (pk_u8)atom->number.num.as.i);
            return;
        }
    }

    pk_cmp_push_atom(lisp, c, atom);
    pk_u32 addr = pk_cmp_addr(c);
    pk_cmp_push_load(lisp, c, (pk_u32)addr);
}

void pk_cmp_lookup(Pocket lisp, PKCompiler *c, PKAtomSymbol *symbol, PK_ENV env) {
    pk_cmp_push_atom(lisp, c, (PKAtom *)symbol);
    pk_u32 addr = pk_cmp_addr(c);

    switch (env) {
        case PK_ENV_VAR: {
            pk_cmp_push_fetch(lisp, c, (pk_u32)addr);
            break;
        }
        case PK_ENV_FUN: {
            pk_cmp_push_ffetch(lisp, c, (pk_u32)addr);
            break;
        }
    }
}

void pk_cmp_let(Pocket lisp, PKCompiler *c, PKAtom *symbol, PK_ENV env) {
    pk_cmp_let_stack(lisp, c, symbol, 0, env);
    pk_cmp_push_byte(lisp, c, PK_OP_POP);
}

void pk_cmp_let_stack(Pocket lisp, PKCompiler *c, PKAtom *symbol, pk_u32 stack_offset, PK_ENV env) {
    pk_cmp_load(lisp, c, symbol);
    if (env == PK_ENV_VAR) {
        pk_cmp_push_let(lisp, c, (pk_u32)stack_offset);
    } else {
        pk_cmp_push_flet(lisp, c, (pk_u32)stack_offset);
    }
}

void pk_cmp_dupe(Pocket lisp, PKCompiler *c, pk_u32 stack_offset) {
    pk_cmp_push_dupe(lisp, c, (pk_u32)stack_offset);
}

void pk_cmp_deinit(Pocket lisp, PKCompiler *c) {
    if (!c->transferred) {
        pk_array_deinit(lisp, &c->atoms);
        pk_bytes_deinit(lisp, &c->bc);
    }
    PK_CALL type = c->type;
    *c = pk_cmp_new(type);
}

void pk_compile_quasiquote_value(Pocket lisp, PKCompiler *c, PKAtom *value, PKAtom **spliced) {
    if (!pk_atom_is_cons(value)) {
        pk_cmp_load(lisp, c, value);
        return;
    }

    PKAtom *a = value->cons.car;

    if (pk_atom_is_symbol(a)) {
        PKAtomSymbol *asymbol = (PKAtomSymbol *)a;

        if (asymbol == lisp->cache.quote) {
            PKAtomCons *quoted = pk_atom_assert_cons(lisp, value->cons.cdr);
            (void)pk_atom_assert_nil(lisp, quoted->cdr);
            pk_cmp_load(lisp, c, (PKAtom *)lisp->cache.quote);
            pk_compile_quasiquote_value(lisp, c, quoted->car, spliced);
            pk_cmp_push_make_list(lisp, c, 2);
            return;
        }

        if (asymbol == lisp->cache.unquote) {
            PKAtom *b = value->cons.cdr;
            if (!pk_atom_is_cons(b)) {
                pk_errors(lisp, pk_str("bad unquote"));
            }
            if (!pk_atom_is_nil(b->cons.cdr)) {
                pk_errors(lisp, pk_str("bad unquote"));
            }
            pk_compile_value(lisp, c, b->cons.car);
            return;
        } else if (asymbol == lisp->cache.unquote_splice) {
            PKAtom *b = value->cons.cdr;
            if (!pk_atom_is_cons(b)) {
                pk_errors(lisp, pk_str("bad unquote splice"));
            }
            if (!pk_atom_is_nil(b->cons.cdr)) {
                pk_errors(lisp, pk_str("bad unquote splice"));
            }
            *spliced = b->cons.car;
            return;
        }
    }
    pk_compile_quasiquote_list(lisp, c, value);
}

void pk_compile_qqlist(Pocket lisp, PKCompiler *c, PKQQ *qq) {
    if (qq->packed_cons) {
        pk_cmp_push_make_list_packed(lisp, c, (pk_u32)qq->count);
    } else {
        pk_cmp_push_make_list(lisp, c, (pk_u32)qq->count);
    }

    qq->packed_cons = false;
    qq->count = 0;
    qq->spliced_count += 1;
}

void pk_compile_quasiquote_list(Pocket lisp, PKCompiler *c, PKAtom *list) {
    PKQQ qq = PK_QQ_EMPTY;

    PKAtom *iter = list;

    while (!pk_atom_is_nil(iter)) {

        PKAtom *spliced = NULL;

        if (pk_atom_is_cons(iter)) {
            pk_compile_quasiquote_value(lisp, c, iter->cons.car, &spliced);
            iter = iter->cons.cdr;
        } else {
            pk_compile_quasiquote_value(lisp, c, iter, &spliced);
            qq.packed_cons = true;
            iter = &PK_ATOM_NIL;
        }

        if (spliced != NULL) {
            qq.spliced = true;
            qq.spliced_last = true;
            pk_compile_qqlist(lisp, c, &qq);
            pk_compile_value(lisp, c, spliced);
        } else {
            qq.spliced_last = false;
            qq.count += 1;
        }
    }

    if (!qq.spliced_last) {
        pk_compile_qqlist(lisp, c, &qq);
    }

    if (qq.spliced) {
        pk_cmp_push_merge_lists(lisp, c, (pk_u32)(qq.spliced_count + 1));
    }
}

void pk_compile_set(Pocket lisp, PKCompiler *c, PKAtom *args, PK_ENV env) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);
    PKAtomCons *b = pk_atom_assert_cons(lisp, a->cdr);
    (void)pk_atom_assert_nil(lisp, b->cdr);
    pk_atom_assert_symbol(lisp, a->car);

    pk_cmp_load(lisp, c, a->car);
    pk_compile_value(lisp, c, b->car);

    switch (env) {
        case PK_ENV_VAR: {
            pk_cmp_push_byte(lisp, c, PK_OP_SET_VAR);
            break;
        }
        case PK_ENV_FUN: {
            pk_cmp_push_byte(lisp, c, PK_OP_SET_FUN);
            break;
        }
    }
}

void pk_compile_protect_evlist(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtom *iter = args;

    while (pk_atom_is_cons(iter)) {
        PKAtom *lfun = pk_atom_compile(lisp, PK_CALL_FUN, iter->cons.car, PK_MODE_EXPRESSION);
        pk_cmp_load(lisp, c, lfun);
        pk_cmp_push_call(lisp, c, 0);
        iter = iter->cons.cdr;
        if (pk_atom_is_cons(iter)) {
            pk_cmp_push_byte(lisp, c, PK_OP_POP);
        }
    }
}

void pk_compile_protect(Pocket lisp, PKCompiler *c, PKAtom *args) {
    pk_cmp_push_byte(lisp, c, PK_OP_PROTECT_BEGIN);
    pk_compile_protect_evlist(lisp, c, args);
    pk_cmp_push_byte(lisp, c, PK_OP_PROTECT_END);
}

void pk_compile_unwind_protect(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);

    pk_cmp_push_byte(lisp, c, PK_OP_UNWIND_PROTECT_BEGIN);

    PKAtom *lfun = pk_atom_compile(lisp, PK_CALL_FUN, a->car, PK_MODE_EXPRESSION);
    pk_cmp_load(lisp, c, lfun);
    pk_cmp_push_byte(lisp, c, PK_OP_UNWIND_PROTECT_CALL);

    pk_compile_protect_evlist(lisp, c, a->cdr);
    if (pk_atom_is_cons(a->cdr)) {
        pk_cmp_push_byte(lisp, c, PK_OP_POP);
    }
    pk_cmp_push_byte(lisp, c, PK_OP_UNWIND_PROTECT_END);
}

void pk_compile_quasiquote(Pocket lisp, PKCompiler *c, PKAtom *value) {
    PKAtom *spliced = NULL;
    pk_compile_quasiquote_value(lisp, c, value, &spliced);
    if (spliced != NULL) {
        pk_errors(lisp, pk_str("bad quasiquote"));
    }
}

void pk_compile_jmp_rec(Pocket lisp, PKCompiler *c, PKAtom *args, pk_u8 op) {
    pk_compile_value(lisp, c, args->cons.car);

    if (pk_atom_is_nil(args->cons.cdr)) {
        return;
    }

    pk_u8 jop = PK_OP_JMP_WHEN;
    if (op == PK_OP_JMP_UNLESS) {
        jop = PK_OP_JMP_UNLESS;
    }
    pk_cmp_push_byte(lisp, c, jop);
    pk_u32 patch = c->bc.count;
    pk_cmp_push_u16(lisp, c, 0);
    pk_writer_raw_u32(lisp, patch);
    pk_cmp_push_byte(lisp, c, PK_OP_POP);

    pk_compile_jmp_rec(lisp, c, args->cons.cdr, op);
}

void pk_compile_jmp(Pocket lisp, PKCompiler *c, PKAtom *args, pk_u8 op, pk_u8 empty_op) {
    pk_u32 mark = pk_writer_save(lisp);

    if (!pk_atom_is_cons(args)) {
        if (pk_atom_is_nil(args)) {
            pk_cmp_push_byte(lisp, c, empty_op);
            pk_writer_restore(lisp, mark);
            return;
        } else {
            pk_writer_restore(lisp, mark);
            pk_error_type2(lisp, args, PK_TYPE_CONS, PK_TYPE_NIL);
            return;
        }
    }

    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_BEGIN);
    pk_compile_jmp_rec(lisp, c, args, op);
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);

    pk_u32 end = pk_cmp_addr(c);
    PKBlob patches = pk_writer_slice_from(lisp, mark);
    for (pk_u32 i = 0; i + 4 <= patches.length; i += 4) {
        pk_u32 patch = pk_bytes_read_u32(patches.e, i);
        pk_cmp_patch_u16(lisp, c, patch, end - patch);
    }

    pk_writer_restore(lisp, mark);
}

void pk_compile_progn(Pocket lisp, PKCompiler *c, PKAtom *atom) {
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_BEGIN);
    pk_compile_evlist(lisp, c, atom);
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);
}

void pk_compile_special_lambda(Pocket lisp, PKCompiler *c, PKAtom *args, PK_CALL call) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);
    PKAtomLFun *lfun = pk_compile_lambda(lisp, call, a->car, a->cdr);
    pk_cmp_load(lisp, c, (PKAtom *)lfun);
}

void pk_compile_special_defun(Pocket lisp, PKCompiler *c, PKAtom *args, PK_CALL call) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);
    (void)pk_atom_assert_symbol(lisp, a->car);
    PKAtomCons *b = pk_atom_assert_cons(lisp, a->cdr);

    PKAtomLFun *lfun = pk_compile_lambda(lisp, call, b->car, b->cdr);

    pk_cmp_load(lisp, c, a->car);
    pk_cmp_load(lisp, c, (PKAtom *)lfun);
    pk_cmp_push_byte(lisp, c, PK_OP_SET_FUN);
    pk_cmp_load(lisp, c, a->car);
}

void pk_compile_special_defvar(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);
    (void)pk_atom_assert_symbol(lisp, a->car);

    pk_cmp_load(lisp, c, a->car);

    if (pk_atom_is_cons(a->cdr)) {
        PKAtomCons *b = pk_atom_assert_cons(lisp, a->cdr);
        (void)pk_atom_assert_nil(lisp, b->cdr);
        pk_compile_value(lisp, c, b->car);
    } else {
        (void)pk_atom_assert_nil(lisp, a->cdr);
        pk_cmp_load_nil(lisp, c);
    }

    pk_cmp_push_byte(lisp, c, PK_OP_SET_VAR);
    pk_cmp_load(lisp, c, a->car);
}

void pk_compile_special_quote(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);
    (void)pk_atom_assert_nil(lisp, a->cdr);
    pk_cmp_load(lisp, c, a->car);
}

void pk_compile_special_while(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);

    PKAtom *predicate = a->car;
    PKAtom *body = a->cdr;

    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_BEGIN);
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_CLEAR);

    pk_u32 start = pk_cmp_addr(c);

    pk_compile_value(lisp, c, predicate);
    pk_cmp_push_byte(lisp, c, PK_OP_JMP_UNLESS);
    pk_u32 patch = c->bc.count;
    pk_cmp_push_u16(lisp, c, 0);
    pk_cmp_push_byte(lisp, c, PK_OP_POP);

    pk_compile_evlist(lisp, c, body);
    pk_cmp_push_byte(lisp, c, PK_OP_JMP_BACK);
    pk_u32 back_operand = c->bc.count;
    pk_u32 back_dist = back_operand - start;
    if (back_dist > UINT16_MAX) {
        pk_errors(lisp, pk_str("jump operand exceeds u16 maximum"));
    }
    pk_cmp_push_u16(lisp, c, back_dist);
    pk_cmp_patch_u16(lisp, c, patch, (back_operand + 2) - patch);

    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);
}

void pk_compile_special_if(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);
    PKAtom *value = a->car;
    PKAtomCons *b = pk_atom_assert_cons(lisp, a->cdr);
    PKAtom *clause_t = b->car;
    PKAtomCons *d = pk_atom_assert_cons(lisp, b->cdr);
    PKAtom *clause_f = d->car;
    (void)pk_atom_assert_nil(lisp, d->cdr);

    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_BEGIN);
    pk_compile_value(lisp, c, value);

    pk_cmp_push_byte(lisp, c, PK_OP_JMP_UNLESS);
    pk_u32 patch_1 = c->bc.count;
    pk_cmp_push_u16(lisp, c, 0);
    pk_cmp_push_byte(lisp, c, PK_OP_POP);

    pk_compile_value(lisp, c, clause_t);
    pk_cmp_push_byte(lisp, c, PK_OP_JMP);
    pk_u32 patch_2 = c->bc.count;
    pk_cmp_push_u16(lisp, c, 0);

    pk_cmp_patch_u16(lisp, c, patch_1, (patch_2 + 2) - patch_1);
    pk_cmp_push_byte(lisp, c, PK_OP_POP);
    pk_compile_value(lisp, c, clause_f);
    pk_cmp_patch_u16(lisp, c, patch_2, c->bc.count - patch_2);

    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);
}

void pk_compile_special_quasiquote(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);
    (void)pk_atom_assert_nil(lisp, a->cdr);
    pk_compile_quasiquote(lisp, c, a->car);
}

void pk_compile_special_string_substitute(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);
    PKAtomString *string = pk_atom_assert_string(lisp, a->car);
    (void)pk_atom_assert_nil(lisp, a->cdr);
    pk_compile_strsub(lisp, c, string->str);
}

void pk_compile_special_let_environment(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, args);
    PKAtomCons *b = pk_atom_assert_cons(lisp, a->car);
    PKAtomCons *d = pk_atom_assert_cons(lisp, b->cdr);
    (void)pk_atom_assert_nil(lisp, d->cdr);

    pk_compile_value(lisp, c, b->car);
    pk_compile_value(lisp, c, d->car);
    pk_cmp_push_byte(lisp, c, PK_OP_LET_ENVIRONMENT);

    pk_compile_evlist(lisp, c, a->cdr);

    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);
}

bool pk_compile_special(Pocket lisp, PKCompiler *c, PKAtomSymbol *symbol, PKAtom *args) {
    if (symbol == lisp->cache.lambda) {
        pk_compile_special_lambda(lisp, c, args, PK_CALL_FUN);
    } else if (symbol == lisp->cache.macro) {
        pk_compile_special_lambda(lisp, c, args, PK_CALL_MACRO);
    } else if (symbol == lisp->cache.defun) {
        pk_compile_special_defun(lisp, c, args, PK_CALL_FUN);
    } else if (symbol == lisp->cache.defmacro) {
        pk_compile_special_defun(lisp, c, args, PK_CALL_MACRO);
    } else if (symbol == lisp->cache.defvar) {
        pk_compile_special_defvar(lisp, c, args);
    } else if (symbol == lisp->cache.quote) {
        pk_compile_special_quote(lisp, c, args);
    } else if (symbol == lisp->cache.sym_while) {
        pk_compile_special_while(lisp, c, args);
    } else if (symbol == lisp->cache.sym_if) {
        pk_compile_special_if(lisp, c, args);
    } else if (symbol == lisp->cache.quasiquote) {
        pk_compile_special_quasiquote(lisp, c, args);
    } else if (symbol == lisp->cache.unquote) {
        pk_errors(lisp, pk_str("unquote outside quasiquote"));
    } else if (symbol == lisp->cache.let) {
        pk_compile_let(lisp, c, args, PK_ENV_VAR);
    } else if (symbol == lisp->cache.flet) {
        pk_compile_let(lisp, c, args, PK_ENV_FUN);
    } else if (symbol == lisp->cache.let_star) {
        pk_compile_let_star(lisp, c, args, PK_ENV_VAR);
    } else if (symbol == lisp->cache.flet_star) {
        pk_compile_let_star(lisp, c, args, PK_ENV_FUN);
    } else if (symbol == lisp->cache.let_environment) {
        pk_compile_special_let_environment(lisp, c, args);
    } else if (symbol == lisp->cache.progn) {
        pk_compile_progn(lisp, c, args);
    } else if (symbol == lisp->cache.string_substitute) {
        pk_compile_special_string_substitute(lisp, c, args);
    } else if (symbol == lisp->cache.var) {
        pk_compile_var(lisp, c, args, PK_ENV_VAR);
    } else if (symbol == lisp->cache.fvar) {
        pk_compile_var(lisp, c, args, PK_ENV_FUN);
    } else if (symbol == lisp->cache.protect) {
        pk_compile_protect(lisp, c, args);
    } else if (symbol == lisp->cache.unwind_protect) {
        pk_compile_unwind_protect(lisp, c, args);
    } else if (symbol == lisp->cache.sym_and) {
        pk_compile_jmp(lisp, c, args, PK_OP_JMP_UNLESS, PK_OP_LOAD_TRUE);
    } else if (symbol == lisp->cache.sym_or) {
        pk_compile_jmp(lisp, c, args, PK_OP_JMP_WHEN, PK_OP_LOAD_NIL);
    } else if (symbol == lisp->cache.setq) {
        pk_compile_set(lisp, c, args, PK_ENV_VAR);
    } else if (symbol == lisp->cache.fsetq) {
        pk_compile_set(lisp, c, args, PK_ENV_FUN);
    } else {
        return false;
    }
    return true;
}

void pk_compile_evlist(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtom *iter = args;

    while (pk_atom_is_cons(iter)) {
        pk_compile_value(lisp, c, iter->cons.car);
        iter = iter->cons.cdr;
        if (pk_atom_is_cons(iter)) {
            pk_cmp_push_byte(lisp, c, PK_OP_POP);
        }
    }
}

void pk_compile_expression(Pocket lisp, PKCompiler *c, PKAtom *expr) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, expr);
    PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, a->car);
    PKAtom *body = a->cdr;

    if (pk_compile_special(lisp, c, symbol, body)) {
        return;
    }

    pk_u32 acc = 0;
    {
        PKAtom *iter = body;
        while (pk_atom_is_cons(iter)) {
            pk_compile_value(lisp, c, iter->cons.car);
            acc += 1;
            iter = iter->cons.cdr;
        }
        if (!pk_atom_is_nil(iter)) {
            pk_errors(lisp, pk_str("malformed list"));
        }
    }

    pk_cmp_load(lisp, c, (PKAtom *)symbol);

    pk_cmp_push_call(lisp, c, (pk_u32)acc);
}

void pk_compile_value(Pocket lisp, PKCompiler *c, PKAtom *value) {
    switch (value->header.type) {
        case PK_ATOMTY_CONS: {
            pk_compile_expression(lisp, c, value);
            break;
        }
        case PK_ATOMTY_SYMBOL: {
            pk_cmp_lookup(lisp, c, (PKAtomSymbol *)value, PK_ENV_VAR);
            break;
        }
        default: {
            pk_cmp_load(lisp, c, value);
            break;
        }
    }
}

PKAtomLFun *pk_compile_compile(Pocket lisp, PKCompiler *c, pk_u8 args, pk_u8 arity, pk_u8 options, PKAtom *props) {
    PKAtomLFun *result = (PKAtomLFun *)pk_atom_alloc(lisp);

    for (pk_u32 i = c->atoms.count; i < c->atoms.capacity; ++i) {
        c->atoms.e[i] = &PK_ATOM_NIL;
    }

    for (pk_u32 i = c->bc.count; i < c->bc.capacity; ++i) {
        c->bc.e[i] = PK_OP_ILLEGAL;
    }

    result->header.type = PK_ATOMTY_LFUN;
    result->type = PK_LFUNTY_INLINE;
    result->as.code.atoms.e = c->atoms.e;
    result->as.code.atoms.length = c->atoms.capacity;
    result->as.code.bc.e = c->bc.e;
    result->as.code.bc.length = c->bc.capacity;
    result->arity = (PKArity) {
        .type = arity,
        .args = args,
        .options = options,
    };
    result->props = PK_HASHMAP_EMPTY;

    pk_atom_lfun_put_alist(lisp, result, props);

    if (c->type == PK_CALL_MACRO) {
        pk_atom_lfun_put(lisp, result, (PKAtom *)lisp->cache.kw_macro, &PK_ATOM_TRUE);
    }

    c->transferred = true;

    return result;
}

PKBodyProps pk_strip_props(Pocket lisp, PKAtom *body) {
    PKAccum props = pk_accum_new(lisp);
    PKAtom *iter = body;
    while (pk_atom_is_cons(iter)) {
        PKAtom *key = iter->cons.car;
        if (!pk_atom_is_keyword(key)) {
            break;
        }
        PKAtom *rest = iter->cons.cdr;
        if (!pk_atom_is_cons(rest)) {
            break;
        }
        PKAtom *value = rest->cons.car;
        pk_accum_push(&props, (PKAtom *)pk_atom_cons(lisp, key, value));
        iter = rest->cons.cdr;
    }
    return (PKBodyProps){
        .props = props.head,
        .body = iter,
    };
}

PKAtomLFun *pk_compile_lambda_(Pocket lisp, PKCompiler *c, PKAtom *args, PKAtom *body) {
    PKLambdaArgs lambda = pk_compile_lambda_args(lisp, c, args);
    PKBodyProps bp = pk_strip_props(lisp, body);
    pk_compile_evlist(lisp, c, bp.body);
    pk_cmp_push_byte(lisp, c, PK_OP_RET);

    return pk_compile_compile(lisp, c, lambda.args, lambda.arity, lambda.option, bp.props);
}

void pk_compile_lambda_body(void *user_closure, Pocket lisp) {
    PKCompileLambdaData *data = (PKCompileLambdaData *)user_closure;
    PKAtomLFun *result = pk_compile_lambda_(lisp, &data->c, data->args, data->body);
    pk_stack_push(lisp, (PKAtom *)result);
}

PKAtomLFun *pk_compile_lambda(Pocket lisp, PK_CALL type, PKAtom *args, PKAtom *body) {
    PKCompileLambdaData data = (PKCompileLambdaData) {
        .c = pk_cmp_new(type),
        .args = args,
        .body = body,
    };

    bool old = pk_gc_set_enable(lisp, false);
    PK_RES result = pk_protect(lisp, &data, pk_compile_lambda_body, 0);
    (void)pk_gc_set_enable(lisp, old);

    if (result == PK_YIELDED) {
        if (!data.c.transferred) {
            pk_cmp_deinit(lisp, &data.c);
        }
        pk_propagate(lisp);
    }

    PKAtom *out = pk_stack_head_pop(lisp);
    return (PKAtomLFun *)out;
}

void pk_atom_compile_body(void *user_closure, Pocket lisp) {
    PKAtomCompileData *data = (PKAtomCompileData *)user_closure;

    if (data->mode == PK_MODE_EXPRESSION) {
        pk_compile_value(lisp, &data->c, data->value);
    } else {
        pk_compile_progn(lisp, &data->c, data->value);
    }
    pk_cmp_push_byte(lisp, &data->c, PK_OP_RET);

    data->result = (PKAtom *)pk_compile_compile(lisp, &data->c, 0, PK_INT_ARITY_NORMAL, 0, &PK_ATOM_NIL);
    pk_stack_push(lisp, data->result);
}

PKAtom *pk_atom_compile(Pocket lisp, PK_CALL type, PKAtom *value, PK_MODE mode) {
    PKAtomCompileData data = (PKAtomCompileData) {
        .c = pk_cmp_new(type),
        .value = value,
        .mode = mode,
        .result = NULL,
    };

    bool old = pk_gc_set_enable(lisp, false);
    PK_RES result = pk_protect_noreturn(lisp, &data, pk_atom_compile_body, 0);
    (void)pk_gc_set_enable(lisp, old);

    if (result == PK_YIELDED) {
        if (!data.c.transferred) {
            pk_cmp_deinit(lisp, &data.c);
        }
        pk_propagate(lisp);
    }

    return data.result;
}
