#include "pocket_internals.h"

void pk_error_unknown_destructure_keyword(Pocket lisp, PKAtomKeyword *keyword) {
    PKStr key = keyword->name->str;
    pk_writer_reset(lisp);
    pk_writer_string(lisp, pk_str("unknown destructure keyword directive: "));
    pk_writer_string(lisp, (PKStr){.c = (char *)(key.c), .length = (size_t)((int)key.length)});
    pk_error_writer(lisp);
}

void pk_compile_destructure_list(Pocket lisp, PKCompiler *c, PKAtom *list, PK_ENV env) {
    PKAtom *iter = list;
    while (pk_atom_is_cons(iter)) {
        PKAtom *atom = iter->cons.car;
        if (pk_atom_is_keyword(atom)) {
            PKAtomKeyword *keyword = (PKAtomKeyword *)atom;
            if (pk_atom_keyword_is_opt(lisp, keyword)) {
                iter = iter->cons.cdr;
                while (pk_atom_is_cons(iter)) {
                    PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, iter->cons.car);
                    pk_cmp_push_byte(lisp, c, PK_OP_LIST_POP_OPTIONAL);
                    pk_cmp_let(lisp, c, (PKAtom *)symbol, env);
                    iter = iter->cons.cdr;
                }
                goto DONE;
            } else if (pk_atom_keyword_is_rest(lisp, keyword)) {
                PKAtomCons *rest = pk_atom_assert_cons(lisp, iter->cons.cdr);
                PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, rest->car);
                pk_cmp_push_byte(lisp, c, PK_OP_LIST_POP_REST);
                pk_cmp_let(lisp, c, (PKAtom *)symbol, env);
                iter = rest->cdr;
                goto DONE;
            } else {
                pk_error_unknown_destructure_keyword(lisp, keyword);
            }
        }
        pk_cmp_push_byte(lisp, c, PK_OP_LIST_POP);
        switch (atom->header.type) {
            case PK_ATOMTY_SYMBOL: {
                pk_cmp_let(lisp, c, atom, env);
                break;
            }
            case PK_ATOMTY_CONS: {
                pk_compile_destructure_list(lisp, c, atom, env);
                break;
            }
            default: {
                pk_error_type3(lisp, atom, PK_TYPE_SYMBOL, PK_TYPE_KEYWORD, PK_TYPE_CONS);
                break;
            }
        }
        iter = iter->cons.cdr;
    }
    DONE:
    pk_cmp_push_byte(lisp, c, PK_OP_POP);
}

size_t pk_lambda_list_symbol_count(Pocket lisp, PKAtom *args) {
    (void)lisp;
    size_t slots = 0;
    PKAtom *iter = args;
    while (pk_atom_is_cons(iter)) {
        PKAtom *atom = iter->cons.car;
        if (pk_atom_is_keyword(atom)) {
            PKAtomKeyword *keyword = (PKAtomKeyword *)atom;
            if (pk_atom_keyword_is_opt(lisp, keyword)) {
                iter = iter->cons.cdr;
                while (pk_atom_is_cons(iter)) {
                    slots += 1;
                    iter = iter->cons.cdr;
                }
                return slots;
            } else if (pk_atom_keyword_is_key(lisp, keyword)) {
                slots += 1;
                return slots;
            } else if (pk_atom_keyword_is_rest(lisp, keyword)) {
                slots += 1;
                return slots;
            }
            return slots;
        }
        slots += 1;
        iter = iter->cons.cdr;
    }
    return slots;
}

PKLambdaArgs pk_compile_lambda_args(Pocket lisp, PKCompiler *c, PKAtom *args) {
    size_t total = pk_lambda_list_symbol_count(lisp, args);
    
    pk_u8 arity = PK_INT_ARITY_NORMAL;
    
    size_t nargs = 0;
    size_t option = 0;
    size_t index = 0;
    
    PKAtom *iter = args;
    while (pk_atom_is_cons(iter)) {
        PKAtom *atom = iter->cons.car;
        size_t relative = pk_index_relative(index, total);
        switch (atom->header.type) {
            case PK_ATOMTY_SYMBOL: {
                pk_cmp_let_stack(lisp, c, atom, relative, PK_ENV_VAR);
                nargs += 1;
                break;
            }
            case PK_ATOMTY_KEYWORD: {
                PKAtomKeyword *keyword = (PKAtomKeyword *)atom;
                if (pk_atom_keyword_is_opt(lisp, keyword)) {
                    arity = PK_INT_ARITY_OPTIONAL;
                    iter = iter->cons.cdr;
                    while (pk_atom_is_cons(iter)) {
                        PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, iter->cons.car);
                        pk_cmp_let_stack(lisp, c, (PKAtom *)symbol, relative, PK_ENV_VAR);
                        nargs += 1;
                        option += 1;
                        index += 1;
                        iter = iter->cons.cdr;
                    }
                    goto DONE;
                } else if (pk_atom_keyword_is_rest(lisp, keyword)) {
                    arity = PK_INT_ARITY_VARIADIC;
                    PKAtomCons *rest = pk_atom_assert_cons(lisp, iter->cons.cdr);
                    PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, rest->car);
                    pk_cmp_let_stack(lisp, c, (PKAtom *)symbol, relative, PK_ENV_VAR);
                    iter = rest->cdr;
                    goto DONE;
                } else if (pk_atom_keyword_is_key(lisp, keyword)) {
                    arity = PK_INT_ARITY_KEYLIST;
                    PKAccum desc = pk_accum_new(lisp);
                    iter = iter->cons.cdr;
                    while (pk_atom_is_cons(iter)) {
                        PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, iter->cons.car);
                        pk_accum_push(&desc, (PKAtom *)pk_atom_symbol_to_keyword(lisp, symbol));
                        pk_accum_push(&desc, (PKAtom *)symbol);
                        iter = iter->cons.cdr;
                    }
                    pk_cmp_dupe(lisp, c, relative);
                    pk_cmp_push_atom(lisp, c, desc.head);
                    size_t desc_idx = c->addr;
                    if (desc_idx <= UINT8_MAX) {
                        pk_cmp_push_op_u8(lisp, c, PK_OP_KEYWORDS_U8, desc_idx);
                    } else if (desc_idx <= UINT16_MAX) {
                        pk_cmp_push_op_u16(lisp, c, PK_OP_KEYWORDS_U16, desc_idx);
                    } else {
                        pk_cmp_push_op_u32(lisp, c, PK_OP_KEYWORDS_U32, desc_idx);
                    }
                    goto DONE;
                } else {
                    pk_error_unknown_destructure_keyword(lisp, keyword);
                }
                break;
            }
            case PK_ATOMTY_CONS: {
                pk_cmp_push_dupe(lisp, c, relative);
                pk_compile_destructure_list(lisp, c, atom, PK_ENV_VAR);
                nargs += 1;
                break;
            }
            default: {
                pk_error_type3(lisp, atom, PK_TYPE_SYMBOL, PK_TYPE_KEYWORD, PK_TYPE_CONS);
                break;
            }
        }
        index += 1;
        iter = iter->cons.cdr;
    }
    DONE:
    
    return (PKLambdaArgs) {
        .args = pk_byte_cast(lisp, nargs),
        .arity = arity,
        .option = pk_byte_cast(lisp, option),
    };
}

void pk_compile_var(Pocket lisp, PKCompiler *c, PKAtom *form, PK_ENV env) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, form);
    PKAtomCons *b = pk_atom_assert_cons(lisp, a->cdr);
    (void)pk_atom_assert_nil(lisp, b->cdr);

    pk_compile_value(lisp, c, b->car);

    PKAtom *atom = a->car;

    switch (atom->header.type) {
        case PK_ATOMTY_SYMBOL: {
            pk_cmp_let_stack(lisp, c, atom, 0, env);
            break;
        }
        case PK_ATOMTY_CONS: {
            pk_cmp_dupe(lisp, c, 0);
            pk_compile_destructure_list(lisp, c, atom, env);
            break;
        }
        default: {
            pk_error_type2(lisp, atom, PK_TYPE_SYMBOL, PK_TYPE_CONS);
            break;
        }
    }
}

void pk_compile_let_destructure(Pocket lisp, PKCompiler *c, PKAtom *binding, PK_ENV env, size_t stack_offset) {
    switch (binding->header.type) {
        case PK_ATOMTY_SYMBOL: {
            pk_cmp_let_stack(lisp, c, binding, stack_offset, env);
            break;
        }
        case PK_ATOMTY_CONS: {
            pk_cmp_dupe(lisp, c, stack_offset);
            pk_compile_destructure_list(lisp, c, binding, env);
            break;
        }
        default: {
            pk_error_type2(lisp, binding, PK_TYPE_SYMBOL, PK_TYPE_CONS);
            break;
        }
    }
}

size_t pk_compile_let_eval(Pocket lisp, PKCompiler *c, PKAtom *bindings) {
    size_t acc = 0;
    PKAtom *iter = bindings;
    while (pk_atom_is_cons(iter)) {
        PKAtom *atom = iter->cons.car;

        switch (atom->header.type) {
            case PK_ATOMTY_SYMBOL: {
                pk_cmp_load_nil(lisp, c);
                break;
            }
            case PK_ATOMTY_CONS: {
                pk_compile_value(lisp, c, pk_atom_second_strict(lisp, atom));
                break;
            }
            default: {
                pk_error_type2(lisp, atom, PK_TYPE_SYMBOL, PK_TYPE_CONS);
                break;
            }
        }
        acc += 1;
        iter = iter->cons.cdr;
    }
    return acc;
}

void pk_compile_let_bind(Pocket lisp, PKCompiler *c, PKAtom *bindings, PK_ENV env, size_t block_size) {
    size_t index = 0;
    PKAtom *iter = bindings;
    while (pk_atom_is_cons(iter)) {
        PKAtom *atom = iter->cons.car;
        size_t relative = pk_index_relative(index, block_size);

        switch (atom->header.type) {
            case PK_ATOMTY_SYMBOL: {
                pk_cmp_let_stack(lisp, c, atom, relative, env);
                break;
            }
            case PK_ATOMTY_CONS: {
                pk_compile_let_destructure(lisp, c, atom->cons.car, env, relative);
                break;
            }
            default: {
                pk_error_type2(lisp, atom, PK_TYPE_SYMBOL, PK_TYPE_CONS);
                break;
            }
        }
        index += 1;
        iter = iter->cons.cdr;
    }
}

void pk_compile_let(Pocket lisp, PKCompiler *c, PKAtom *form, PK_ENV env) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, form);
    PKAtom *bindings = a->car;
    PKAtom *body = a->cdr;
    
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_BEGIN);
    
    pk_compile_let_bind(lisp, c, bindings, env, pk_compile_let_eval(lisp, c, bindings));
    pk_compile_evlist(lisp, c, body);
    
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);
}

void pk_compile_let_star_eval_bind(Pocket lisp, PKCompiler *c, PKAtom *bindings, PK_ENV env) {
    PKAtom *iter = bindings;
    while (pk_atom_is_cons(iter)) {
        PKAtom *atom = iter->cons.car;

        switch (atom->header.type) {
            case PK_ATOMTY_SYMBOL: {
                pk_cmp_load_nil(lisp, c);
                pk_cmp_let_stack(lisp, c, atom, 0, env);
                break;
            }
            case PK_ATOMTY_CONS: {
                pk_compile_value(lisp, c, pk_atom_second_strict(lisp, atom));
                pk_compile_let_destructure(lisp, c, atom->cons.car, env, 0);
                break;
            }
            default: {
                pk_error_type2(lisp, atom, PK_TYPE_SYMBOL, PK_TYPE_CONS);
                break;
            }
        }
        iter = iter->cons.cdr;
    }
}
    
void pk_compile_let_star(Pocket lisp, PKCompiler *c, PKAtom *form, PK_ENV env) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, form);
    PKAtom *bindings = a->car;
    PKAtom *body = a->cdr;
    
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_BEGIN);
    
    pk_compile_let_star_eval_bind(lisp, c, bindings, env);
    pk_compile_evlist(lisp, c, body);
    
    pk_cmp_push_byte(lisp, c, PK_OP_BLOCK_END);
}
