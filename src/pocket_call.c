#include "pocket_internals.h"

PKCallConv pk_callconv_(Pocket lisp, PK_FUNTY type, size_t args, PKArity arity) {
    PKStr fname = PK_STR_EMPTY;
    if (type == PK_FUNTY_LISP) {
        fname = pk_str("lisp");
    } else {
        fname = pk_str("c");
    }
    switch (arity.type) {
        case PK_INT_ARITY_NORMAL: {
            if (args != arity.args) {
                pk_writer_reset(lisp);
                pk_writer_string(lisp, pk_str("pk_callconv_: "));
                pk_writer_string(lisp, fname);
                pk_writer_string(lisp, pk_str(" function expects exactly "));
                pk_writer_size_t(lisp, arity.args);
                pk_writer_string(lisp, pk_str(" args, got "));
                pk_writer_size_t(lisp, args);
                pk_error_writer(lisp);
                return PK_CALLCONV_EMPTY;
            } else {
                return (PKCallConv) {
                    .args = args,
                    .variadic_count = 0,
                    .extra_nils = 0,
                };
            }
        }
        case PK_INT_ARITY_OPTIONAL: {
            pk_u8 min = arity.args - arity.options;
            if (args < min) {
                pk_writer_reset(lisp);
                pk_writer_string(lisp, pk_str("pk_callconv_: "));
                pk_writer_string(lisp, fname);
                pk_writer_string(lisp, pk_str(" function expects at least "));
                pk_writer_size_t(lisp, min);
                pk_writer_string(lisp, pk_str(" args (of "));
                pk_writer_size_t(lisp, arity.args);
                pk_writer_string(lisp, pk_str(", "));
                pk_writer_size_t(lisp, arity.options);
                pk_writer_string(lisp, pk_str(" optional), got "));
                pk_writer_size_t(lisp, args);
                pk_error_writer(lisp);
                return PK_CALLCONV_EMPTY;
            } else if (args > arity.args) {
                pk_writer_reset(lisp);
                pk_writer_string(lisp, pk_str("pk_callconv_: "));
                pk_writer_string(lisp, fname);
                pk_writer_string(lisp, pk_str(" function expects at most "));
                pk_writer_size_t(lisp, arity.args);
                pk_writer_string(lisp, pk_str(" args (of "));
                pk_writer_size_t(lisp, arity.args);
                pk_writer_string(lisp, pk_str(", "));
                pk_writer_size_t(lisp, arity.options);
                pk_writer_string(lisp, pk_str(" optional), got "));
                pk_writer_size_t(lisp, args);
                pk_error_writer(lisp);
                return PK_CALLCONV_EMPTY;
            } else {
                return (PKCallConv) {
                    .args = arity.args,
                    .extra_nils = arity.args - args,
                    .variadic_count = 0,
                };
            }
        }
        case PK_INT_ARITY_VARIADIC:
        case PK_INT_ARITY_KEYLIST: {
            if (args == arity.args) {
                if (type == PK_FUNTY_LISP) {
                    return (PKCallConv) {
                        .args = args + 1,
                        .extra_nils = 1,
                        .variadic_count = 0,
                    };
                } else {
                    return (PKCallConv) {
                        .args = args,
                        .extra_nils = 0,
                        .variadic_count = 0,
                    };
                }
            } else if (args > arity.args) {
                if (type == PK_FUNTY_LISP) {
                    return (PKCallConv) {
                        .args = arity.args + 1,
                        .extra_nils = 0,
                        .variadic_count = args - arity.args,
                    };
                } else {
                    return (PKCallConv) {
                        .args = args,
                        .extra_nils = 0,
                        .variadic_count = 0,
                    };
                }
            } else {
                pk_writer_reset(lisp);
                pk_writer_string(lisp, pk_str("pk_callconv_: "));
                pk_writer_string(lisp, fname);
                pk_writer_string(lisp, pk_str(" function expects at least "));
                pk_writer_size_t(lisp, arity.args);
                pk_writer_string(lisp, pk_str(" args, got "));
                pk_writer_size_t(lisp, args);
                pk_error_writer(lisp);
                return PK_CALLCONV_EMPTY;
            }
        }
        default: {
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_callconv_: unknown arity type "));
            pk_writer_size_t(lisp, arity.type);
            pk_error_writer(lisp);
            return PK_CALLCONV_EMPTY;
        }
    }
}

PKCallConv pk_callconv(Pocket lisp, PKAtom *function, size_t args) {
    switch (function->header.type) {
        case PK_ATOMTY_CFUN: return pk_callconv_(lisp, PK_FUNTY_C, args, function->cfun.arity);
        case PK_ATOMTY_LFUN: return pk_callconv_(lisp, PK_FUNTY_LISP, args, function->lfun.arity);
        default: {
            pk_error_type(lisp, function, PK_TYPE_FUNCTION);
            return PK_CALLCONV_EMPTY;
        }
    }
}

PKAtom *pk_funcall_resolve_function(Pocket lisp, PKAtom *symbol) {
    if (!pk_atom_is_symbol(symbol)) {
        return symbol;
    }
    
    PKAtomSymbol *asym = (PKAtomSymbol *)symbol;

    PKAtom *fetch = pk_env_fetch_or_undefined(lisp, PK_ENV_FUN, asym);
    if (pk_atom_is_undefined(fetch)) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("undefined function: "));
        pk_writer_atom_with_error_rules(lisp, symbol);
        pk_error_writer(lisp);
        return &PK_ATOM_NIL;
    } else {
        return fetch;
    }
}

void pk_funcall_(Pocket lisp, PK_CALL call, size_t args) {
    if (args > UINT8_MAX) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("args of: "));
        pk_writer_size_t(lisp, args);
        pk_writer_string(lisp, pk_str(", exceeds the maximum of: "));
        pk_writer_size_t(lisp, UINT8_MAX);
        pk_error_writer(lisp);
        return;
    }

    PKAtoms slice = pk_stack_slice_down(lisp, args + 1);

    PKAtom *symbol = slice.e[slice.length - 1];
    
    PKAtom *function = pk_funcall_resolve_function(lisp, symbol);

    PKCallConv cc = pk_callconv(lisp, function, args);

    pk_pop(lisp);

    for (size_t i = 0; i < cc.extra_nils; ++i) {
        pk_push_nil(lisp);
    }
    if (cc.variadic_count > 0) {
        pk_stack_op_list(lisp, cc.variadic_count);
    }

    pk_frame_push(lisp, symbol, function, cc.args);

    {
        bool macro = pk_atom_is_macro(lisp, function);
        if (macro && (call == PK_CALL_FUN)) {
            pk_errors(lisp, pk_str("expected a function, got a macro"));
            return;
        }
        if (!macro && (call == PK_CALL_MACRO)) {
            pk_errors(lisp, pk_str("expected a macro, got a function"));
            return;
        }
    }

    switch (function->header.type) {
        case PK_ATOMTY_CFUN: {
            pk_atom_cfun_exec(lisp, (PKAtomCFun *)function);
            break;
        }
        case PK_ATOMTY_LFUN: {
            pk_atom_lfun_exec(lisp, (PKAtomLFun *)function);
            break;
        }
        default: {
            pk_error_type(lisp, function, PK_TYPE_FUNCTION);
            break;
        }
    }
    
    pk_frame_return_push(lisp);
    pk_gc_collect_internal(lisp, PK_GC_AUTO);
}

void pk_error_stacktrace(Pocket lisp) {
    if (pk_env_fetch_or_is_true(lisp, PK_ENV_VAR, lisp->cache.error_trace)) {
        pk_stacktrace_internal(lisp, (PKAtom *)lisp->cache.error);
    }
}

PK_RES pk_int_funcall(Pocket lisp, PK_CALL call, size_t args) {
    PKJmp jmp;
    pk_jmp_enter(lisp, &jmp);
    
    if (setjmp(jmp.buf) != 0) {
        pk_gc_collect_internal(lisp, PK_GC_AUTO);
        pk_error_stacktrace(lisp);
        return PK_YIELDED;
    }
    
    pk_funcall_(lisp, call, args);
    pk_jmp_leave(lisp);

    return PK_OK;
}

PK_RES pk_int_fastcall(Pocket lisp, void *user_closure, PKFun fun, size_t args, PKAtom *frame) {
    if (args > UINT8_MAX) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("args of: "));
        pk_writer_size_t(lisp, args);
        pk_writer_string(lisp, pk_str(", exceeds the maximum of: "));
        pk_writer_size_t(lisp, UINT8_MAX);
        pk_error_writer(lisp);
        return PK_YIELDED;
    }

    PKJmp jmp;
    pk_jmp_enter(lisp, &jmp);

    if (setjmp(jmp.buf) != 0) {
        pk_gc_collect_internal(lisp, PK_GC_AUTO);
        pk_error_stacktrace(lisp);
        return PK_YIELDED;
    }

    pk_frame_push(lisp, frame, &PK_ATOM_NIL, args);

    fun(user_closure, lisp);

    pk_frame_return_push(lisp);
    pk_gc_collect_internal(lisp, PK_GC_AUTO);

    pk_jmp_leave(lisp);

    return PK_OK;
}

PK_RES pk_protect(Pocket lisp, void *user_closure, PKFun fun, size_t args) {
    pk_frame_push(lisp, (PKAtom *)lisp->cache.protect, &PK_ATOM_NIL, args);
    pk_frame_mode_set_protect(lisp);
    PK_RES result = pk_int_fastcall(lisp, user_closure, fun, args, (PKAtom *)lisp->cache.protect);
    pk_frame_return_push(lisp);
    return result;
}

PK_RES pk_protect_noreturn(Pocket lisp, void *user_closure, PKFun fun, size_t args) {
    pk_frame_push(lisp, (PKAtom *)lisp->cache.protect, &PK_ATOM_NIL, args);
    pk_frame_mode_set_protect(lisp);
    PK_RES result = pk_int_fastcall(lisp, user_closure, fun, args, (PKAtom *)lisp->cache.protect);
    if (result == PK_YIELDED) {
        pk_frame_return_push(lisp);
    } else {
        pk_frame_unwind(lisp);
    }
    return result;
}
    
PK_RES pk_atom_catch(Pocket lisp, PKAtomSymbol *symbol, void *user_closure, PKFun fun, size_t args) {
    pk_frame_push(lisp, (PKAtom *)symbol, &PK_ATOM_NIL, args);
    pk_frame_mode_set_catch(lisp, symbol);
    PK_RES result = pk_int_fastcall(lisp, user_closure, fun, args, (PKAtom *)symbol);
    pk_frame_return_push(lisp);
    return result;
}

