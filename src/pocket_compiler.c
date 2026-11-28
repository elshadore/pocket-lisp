#include "pocket_internals.h"

#define PK_QQ_EMPTY (PKQQ){ \
    .count = 0, \
    .spliced_count = 0, \
    .spliced = false, \
    .spliced_last = false, \
    .packed_cons = false, \
}

typedef struct PKQQ_ {
    size_t count;
    size_t spliced_count;
    bool spliced;
    bool spliced_last;
    bool packed_cons;
} PKQQ;

typedef struct PKAtomCompileData_ {
    PKCompiler c;
    PKAtom *value;
    PK_MODE mode;
    PKAtom *result;
} PKAtomCompileData;

typedef struct PKCompileLambdaData_ {
    PKCompiler c;
    PKAtom *args;
    PKAtom *body;
} PKCompileLambdaData;

typedef struct PKCompileJmpData_ {
    PKBytes patches;
    PKCompiler *c;
    PKAtom *args;
    pk_u8 op;
    pk_u8 empty_op;
} PKCompileJmpData;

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

void pk_cmp_link(Pocket lisp, PKCompiler *c) {
    c->next = lisp->compilers;
    lisp->compilers = c;
}

void pk_cmp_unlink(Pocket lisp, PKCompiler *c) {
    PKCompiler **iter = &lisp->compilers;
    while (*iter != NULL) {
        if (*iter == c) {
            *iter = c->next;
            c->next = NULL;
            return;
        }
        iter = &(*iter)->next;
    }
}

#define pk_cmp_addr(c_) ((c_)->addr)

void pk_cmp_patch_byte(Pocket lisp, PKCompiler *c, pk_u8 addr, pk_u8 byte) {
    if (addr >= c->bc.count) {
        pk_errors(lisp, pk_str("bad byte address"));
    }
    c->bc.e[addr] = byte;
}

void pk_cmp_push_byte(Pocket lisp, PKCompiler *c, pk_u8 byte) {
    if (c->bc.count >= UINT8_MAX) {
        pk_errors(lisp, pk_str("bytecode too big"));
    }

    c->addr = (pk_u8)c->bc.count;

    pk_bytes_push(lisp, &c->bc, byte, 8);
}

void pk_cmp_push_any(Pocket lisp, PKCompiler *c, size_t value) {
    if (value > UINT8_MAX) {
        pk_errors(lisp, pk_str("address too big"));
    }

    pk_cmp_push_byte(lisp, c, (pk_u8)value);
}

void pk_cmp_push_atom(Pocket lisp, PKCompiler *c, PKAtom *atom) {
    if (c->atoms.count >= UINT8_MAX) {
        pk_errors(lisp, pk_str("too many atoms"));
    }

    for (size_t i = 0; i < c->atoms.count; ++i) {
        PKAtom *cmp = c->atoms.e[i];
        if (pk_atom_eq(lisp, atom, cmp)) {
            c->addr = (pk_u8)i;
            return;
        }
    }

    c->addr = (pk_u8)c->atoms.count;
    pk_array_push(lisp, &c->atoms, atom, 8);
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

    pk_cmp_push_atom(lisp, c, atom);
    pk_u8 addr = pk_cmp_addr(c);

    pk_cmp_push_byte(lisp, c, PK_OP_LOAD);
    pk_cmp_push_byte(lisp, c, addr);
}

void pk_cmp_lookup(Pocket lisp, PKCompiler *c, PKAtomSymbol *symbol, PK_ENV env) {
    pk_cmp_push_atom(lisp, c, (PKAtom *)symbol);
    pk_u8 addr = pk_cmp_addr(c);

    switch (env) {
        case PK_ENV_VAR: {
            pk_cmp_push_byte(lisp, c, PK_OP_FETCH);
            break;
        }
        case PK_ENV_FUN: {
            pk_cmp_push_byte(lisp, c, PK_OP_FFETCH);
            break;
        }
    }

    pk_cmp_push_byte(lisp, c, addr);
}

void pk_cmp_let(Pocket lisp, PKCompiler *c, PKAtom *symbol, PK_ENV env) {
    pk_cmp_let_stack(lisp, c, symbol, 0, env);
    pk_cmp_push_byte(lisp, c, PK_OP_POP);
}

void pk_cmp_let_stack(Pocket lisp, PKCompiler *c, PKAtom *symbol, size_t stack_offset, PK_ENV env) {
    pk_cmp_load(lisp, c, symbol);
    if (env == PK_ENV_VAR) {
        pk_cmp_push_byte(lisp, c, PK_OP_LET);
    } else {
        pk_cmp_push_byte(lisp, c, PK_OP_FLET);
    }
    pk_cmp_push_byte(lisp, c, stack_offset);
}

void pk_cmp_dupe(Pocket lisp, PKCompiler *c, size_t stack_offset) {
    pk_cmp_push_byte(lisp, c, PK_OP_DUPE);
    pk_cmp_push_any(lisp, c, stack_offset);
}

void pk_cmp_deinit(Pocket lisp, PKCompiler *c) {
    if (!c->transferred) {
        pk_free(lisp, c->atoms.e);
        pk_free(lisp, c->bc.e);
    }
    PK_CALL type = c->type;
    *c = pk_cmp_new(type);
}

PKAtomLFun *pk_compile_lambda_(Pocket lisp, PKCompiler *c, PKAtom *args, PKAtom *body);
PKAtomLFun *pk_compile_lambda(Pocket lisp, PK_CALL type, PKAtom *args, PKAtom *body);

void pk_compile_quasiquote(Pocket lisp, PKCompiler *c, PKAtom *value);
void pk_compile_quasiquote_list(Pocket lisp, PKCompiler *c, PKAtom *list);
void pk_compile_quasiquote_value(Pocket lisp, PKCompiler *c, PKAtom *value, PKAtom **spliced);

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
            pk_cmp_push_byte(lisp, c, PK_OP_MAKE_LIST);
            pk_cmp_push_byte(lisp, c, 2);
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
        pk_cmp_push_byte(lisp, c, PK_OP_MAKE_LIST_PACKED);
    } else {
        pk_cmp_push_byte(lisp, c, PK_OP_MAKE_LIST);
    }
    pk_cmp_push_any(lisp, c, qq->count);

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
        pk_cmp_push_byte(lisp, c, PK_OP_MERGE_LISTS);
        pk_cmp_push_any(lisp, c, qq.spliced_count + 1);
    }
}

PKAtom *pk_cons_last(Pocket lisp, PKAtom *list) {
    (void)lisp;

    PKAtom *last = &PK_ATOM_NIL;
    PKAtom *iter = list;
    while (pk_atom_is_cons(iter)) {
        last = iter->cons.car;
        iter = iter->cons.cdr;
    }
    return last;
}

void pk_compile_evlist_except_last(Pocket lisp, PKCompiler *c, PKAtom *args) {
    PKAtom *iter = args;
    while (pk_atom_is_cons(iter) && pk_atom_is_cons(iter->cons.cdr)) {
        pk_compile_value(lisp, c, iter->cons.car);
        iter = iter->cons.cdr;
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
        pk_cmp_push_byte(lisp, c, PK_OP_CALL);
        pk_cmp_push_byte(lisp, c, 0);
        iter = iter->cons.cdr;
    }
}

void pk_compile_protect(Pocket lisp, PKCompiler *c, PKAtom *args) {
    pk_cmp_push_byte(lisp, c, PK_OP_PROTECT_BEGIN);
    pk_compile_protect_evlist(lisp, c, args);
    pk_cmp_push_byte(lisp, c, PK_OP_PROTECT_END);
}

void pk_compile_quasiquote(Pocket lisp, PKCompiler *c, PKAtom *value) {
    PKAtom *spliced = NULL;
    pk_compile_quasiquote_value(lisp, c, value, &spliced);
    if (spliced != NULL) {
        pk_errors(lisp, pk_str("bad quasiquote"));
    }
}

void pk_compile_jmp_rec_(Pocket lisp, PKCompiler *c, PKAtom *args, pk_u8 op, PKBytes *patches) {
    pk_compile_value(lisp, c, args->cons.car);

    if (pk_atom_is_nil(args->cons.cdr)) {
        return;
    }

    pk_cmp_push_byte(lisp, c, op);
    pk_cmp_push_byte(lisp, c, 0);
    pk_bytes_push(lisp, patches, pk_cmp_addr(c), 16);

    pk_compile_jmp_rec_(lisp, c, args->cons.cdr, op, patches);
}

void pk_compile_jmp_(Pocket lisp, PKCompiler *c, PKAtom *args, pk_u8 op, pk_u8 empty_op, PKBytes *patches) {
    if (!pk_atom_is_cons(args)) {
        if (pk_atom_is_nil(args)) {
            pk_cmp_push_byte(lisp, c, empty_op);
            return;
        } else {
            pk_error_type2(lisp, args, PK_TYPE_CONS, PK_TYPE_NIL);
            return;
        }
    }

    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_BEGIN);
    pk_compile_jmp_rec_(lisp, c, args, op, patches);
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);

    pk_u8 end = pk_cmp_addr(c);
    for (size_t i = 0; i < patches->count; ++i) {
        pk_cmp_patch_byte(lisp, c, patches->e[i], end - patches->e[i]);
    }
}

void pk_compile_jmp_body(void *user_closure, Pocket lisp) {
    PKCompileJmpData *data = (PKCompileJmpData *)user_closure;
    pk_compile_jmp_(lisp, data->c, data->args, data->op, data->empty_op, &data->patches);
}

void pk_compile_jmp(Pocket lisp, PKCompiler *c, PKAtom *args, pk_u8 op, pk_u8 empty_op) {
    PKCompileJmpData data = (PKCompileJmpData) {
        .patches = PK_BYTES_EMPTY,
        .c = c,
        .args = args,
        .op = op,
        .empty_op = empty_op,
    };

    PK_RES result = pk_protect_noreturn(lisp, &data, pk_compile_jmp_body, 0);
    pk_free(lisp, data.patches.e);

    if (result == PK_YIELDED) {
        pk_propagate(lisp);
    }
}

void pk_compile_progn(Pocket lisp, PKCompiler *c, PKAtom *atom) {
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_BEGIN);
    pk_compile_evlist(lisp, c, atom);
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);
}

bool pk_compile_special(Pocket lisp, PKCompiler *c, PKAtomSymbol *symbol, PKAtom *args) {
    if (symbol == lisp->cache.lambda) {
        PKAtomCons *a = pk_atom_assert_cons(lisp, args);
        PKAtomLFun *lfun = pk_compile_lambda(lisp, PK_CALL_FUN, a->car, a->cdr);
        pk_cmp_load(lisp, c, (PKAtom *)lfun);
    } else if (symbol == lisp->cache.macro) {
        PKAtomCons *a = pk_atom_assert_cons(lisp, args);
        PKAtomLFun *lfun = pk_compile_lambda(lisp, PK_CALL_MACRO, a->car, a->cdr);
        pk_cmp_load(lisp, c, (PKAtom *)lfun);
    } else if ((symbol == lisp->cache.defun) || (symbol == lisp->cache.defmacro)) {
        PKAtomCons *a = pk_atom_assert_cons(lisp, args);
        (void)pk_atom_assert_symbol(lisp, a->car);
        PKAtomCons *b = pk_atom_assert_cons(lisp, a->cdr);

        PK_CALL call = PK_CALL_FUN;
        if (symbol == lisp->cache.defmacro) {
            call = PK_CALL_MACRO;
        }

        PKAtomLFun *lfun = pk_compile_lambda(lisp, call, b->car, b->cdr);

        pk_cmp_load(lisp, c, a->car);
        pk_cmp_load(lisp, c, (PKAtom *)lfun);
        pk_cmp_push_byte(lisp, c, PK_OP_SET_FUN);
        pk_cmp_load(lisp, c, a->car);
    } else if (symbol == lisp->cache.defvar) {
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
    } else if (symbol == lisp->cache.quote) {
        PKAtomCons *a = pk_atom_assert_cons(lisp, args);
        (void)pk_atom_assert_nil(lisp, a->cdr);
        pk_cmp_load(lisp, c, a->car);
    } else if (symbol == lisp->cache.sym_while) {
        PKAtomCons *a = pk_atom_assert_cons(lisp, args);

        PKAtom *predicate = a->car;
        PKAtom *body = a->cdr;

        pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_BEGIN);
        pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_CLEAR);

        pk_u8 start = pk_cmp_addr(c);

        pk_compile_value(lisp, c, predicate);
        pk_cmp_push_byte(lisp, c, PK_OP_JMP_UNLESS);
        pk_cmp_push_byte(lisp, c, 0);

        pk_u8 patch = pk_cmp_addr(c);

        pk_compile_evlist(lisp, c, body);
        pk_cmp_push_byte(lisp, c, PK_OP_JMP_BACK);
        pk_cmp_push_byte(lisp, c, pk_cmp_addr(c) - start + 1);
        pk_cmp_patch_byte(lisp, c, patch, pk_cmp_addr(c) + 1 - patch);

        pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);
    } else if (symbol == lisp->cache.sym_if) {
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
        pk_cmp_push_byte(lisp, c, 0);
        pk_u8 patch_1 = pk_cmp_addr(c);

        pk_compile_value(lisp, c, clause_t);
        pk_cmp_push_byte(lisp, c, PK_OP_JMP);
        pk_cmp_push_byte(lisp, c, 0);
        pk_u8 patch_2 = pk_cmp_addr(c);

        pk_u8 jump_to_f = patch_2 + 1 - patch_1;
        pk_compile_value(lisp, c, clause_f);
        pk_u8 jump_from_t = pk_cmp_addr(c) + 1 - patch_2;

        pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);

        pk_cmp_patch_byte(lisp, c, patch_1, jump_to_f);
        pk_cmp_patch_byte(lisp, c, patch_2, jump_from_t);
    } else if (symbol == lisp->cache.quasiquote) {
        PKAtomCons *a = pk_atom_assert_cons(lisp, args);
        (void)pk_atom_assert_nil(lisp, a->cdr);
        pk_compile_quasiquote(lisp, c, a->car);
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
    } else if (symbol == lisp->cache.progn) {
        pk_compile_progn(lisp, c, args);
    } else if (symbol == lisp->cache.string_substitute) {
        PKAtomCons *a = pk_atom_assert_cons(lisp, args);
        PKAtomString *string = pk_atom_assert_string(lisp, a->car);
        (void)pk_atom_assert_nil(lisp, a->cdr);
        pk_compile_strsub(lisp, c, string->str);
    } else if (symbol == lisp->cache.var) {
        pk_compile_var(lisp, c, args, PK_ENV_VAR);
    } else if (symbol == lisp->cache.fvar) {
        pk_compile_var(lisp, c, args, PK_ENV_FUN);
    } else if (symbol == lisp->cache.protect) {
        pk_compile_protect(lisp, c, args);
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
    }
}

void pk_compile_expression(Pocket lisp, PKCompiler *c, PKAtom *expr) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, expr);
    PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, a->car);
    PKAtom *body = a->cdr;

    if (pk_compile_special(lisp, c, symbol, body)) {
        return;
    }

    size_t acc = 0;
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

    if (acc >= UINT8_MAX) {
        pk_errors(lisp, pk_str("too many expressions"));
    }

    pk_cmp_load(lisp, c, (PKAtom *)symbol);

    pk_cmp_push_byte(lisp, c, PK_OP_CALL);
    pk_cmp_push_byte(lisp, c, (pk_u8)acc);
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

PKAtomLFun *pk_compile_compile(Pocket lisp, PKCompiler *c, pk_u8 args, pk_u8 arity, pk_u8 options) {
    PKAtomLFun *result = (PKAtomLFun *)pk_atom_alloc(lisp);

    for (size_t i = c->atoms.count; i < c->atoms.capacity; ++i) {
        c->atoms.e[i] = &PK_ATOM_NIL;
    }

    for (size_t i = c->bc.count; i < c->bc.capacity; ++i) {
        c->bc.e[i] = PK_OP_ILLEGAL;
    }

    if (c->type == PK_CALL_FUN) {
        result->header.type = PK_ATOMTY_LFUN;
    } else {
        result->header.type = PK_ATOMTY_LMACRO;
    }
    result->atoms.e = c->atoms.e;
    result->atoms.length = c->atoms.capacity;
    result->bc.e = c->bc.e;
    result->bc.length = c->bc.capacity;
    result->arity = (PKArity) {
        .type = arity,
        .args = args,
        .options = options,
    };
    result->props = PK_HASHMAP_EMPTY;

    c->transferred = true;

    return result;
}

PKAtomLFun *pk_compile_lambda_(Pocket lisp, PKCompiler *c, PKAtom *args, PKAtom *body) {
    PKLambdaArgs lambda = pk_compile_lambda_args(lisp, c, args);
    pk_compile_evlist(lisp, c, body);
    pk_cmp_push_byte(lisp, c, PK_OP_RET);

    return pk_compile_compile(lisp, c, lambda.args, lambda.arity, lambda.option);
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

    pk_cmp_link(lisp, &data.c);
    PK_RES result = pk_protect(lisp, &data, pk_compile_lambda_body, 0);
    pk_cmp_unlink(lisp, &data.c);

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

    data->result = (PKAtom *)pk_compile_compile(lisp, &data->c, 0, PK_INT_ARITY_NORMAL, 0);
    pk_stack_push(lisp, data->result);
}

PKAtom *pk_atom_compile(Pocket lisp, PK_CALL type, PKAtom *value, PK_MODE mode) {
    PKAtomCompileData data = (PKAtomCompileData) {
        .c = pk_cmp_new(type),
        .value = value,
        .mode = mode,
        .result = NULL,
    };

    pk_cmp_link(lisp, &data.c);
    PK_RES result = pk_protect_noreturn(lisp, &data, pk_atom_compile_body, 0);
    pk_cmp_unlink(lisp, &data.c);

    if (result == PK_YIELDED) {
        if (!data.c.transferred) {
            pk_cmp_deinit(lisp, &data.c);
        }
        pk_propagate(lisp);
    }

    return data.result;
}
