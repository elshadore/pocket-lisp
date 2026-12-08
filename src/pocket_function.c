#include "pocket_internals.h"

PKAtomCFun *pk_atom_cfun(Pocket lisp, void *user_closure, PKFun fun, PK_CALL call, PKFunArgs *args) {
    if (args->arity == PK_ARITY_OPTIONAL) {
        if (args->options == 0) {
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_cfun: optional arity requires at least 1 optional, got 0"));
            pk_error_writer(lisp);
            return NULL;
        }
        if (args->options > args->args) {
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_cfun: "));
            pk_writer_u32(lisp, args->options);
            pk_writer_string(lisp, pk_str(" options exceeds the "));
            pk_writer_u32(lisp, args->args);
            pk_writer_string(lisp, pk_str(" declared args"));
            pk_error_writer(lisp);
            return NULL;
        }
    }
    
    PKAtomCFun *atom = (PKAtomCFun *)pk_atom_alloc(lisp);

    atom->header.type = PK_ATOMTY_CFUN;
    
    atom->user_closure = user_closure;
    atom->fun = fun;
    atom->arity = (PKArity) {
        .type = (pk_u8)args->arity,
        .args = args->args,
        .options = args->options,
    };
    atom->props = PK_HASHMAP_EMPTY;

    if (call == PK_CALL_MACRO) {
        pk_atom_cfun_put(lisp, atom, (PKAtom *)lisp->cache.kw_macro, &PK_ATOM_TRUE);
    }

    return atom;
}

PKAtom *pk_atom_cfun_put(Pocket lisp, PKAtomCFun *cfun, PKAtom *key, PKAtom *value) {
    return pk_atom_property_put(lisp, (PKAtom *)cfun, &cfun->props, key, value);
}

PKAtom *pk_atom_cfun_remove(Pocket lisp, PKAtomCFun *cfun, PKAtom *key) {
    return pk_atom_property_remove(lisp, &cfun->props, key);
}

PKAtom *pk_atom_cfun_get(Pocket lisp, PKAtomCFun *cfun, PKAtom *key) {
    return pk_atom_property_get(lisp, &cfun->props, key);
}

PKAtom *pk_atom_cfun_get_or(Pocket lisp, PKAtomCFun *cfun, PKAtom *key, PKAtom *or) {
    return pk_atom_property_get_or(lisp, &cfun->props, key, or);
}

bool pk_atom_cfun_is_property(Pocket lisp, PKAtomCFun *cfun, PKAtom *key) {
    return pk_atom_property_is_property(lisp, &cfun->props, key);
}

PKAtom *pk_atom_cfun_to_plist(Pocket lisp, PKAtomCFun *cfun) {
    return pk_atom_property_to_plist(lisp, &cfun->props);
}

PKAtom *pk_atom_cfun_put_plist(Pocket lisp, PKAtomCFun *cfun, PKAtom *plist) {
    return pk_atom_property_put_plist(lisp, (PKAtom *)cfun, &cfun->props, plist);
}

PKAtom *pk_atom_cfun_put_alist(Pocket lisp, PKAtomCFun *cfun, PKAtom *alist) {
    return pk_atom_property_put_alist(lisp, (PKAtom *)cfun, &cfun->props, alist);
}

PKAtom *pk_atom_cfun_to_alist(Pocket lisp, PKAtomCFun *cfun) {
    return pk_atom_properties_to_alist(lisp, &cfun->props);
}

PKAtom *pk_atom_cfun_properties_clear(Pocket lisp, PKAtomCFun *cfun) {
    return pk_atom_properties_clear(lisp, (PKAtom *)cfun, &cfun->props);
}

void pk_atom_cfun_exec(Pocket lisp, PKAtomCFun *cfun) {
    (cfun->fun)(cfun->user_closure, lisp);
}

void pk_atom_lfun_exec(Pocket lisp, PKAtomLFun *lfun) {
    PKVM vm = pk_vm_init((PKAtom *)lfun);
    pk_vm_exec(lisp, &vm);
}

PKAtomCFun *pk_atom_cfun_clone(Pocket lisp, PKAtomCFun *cfun) {
    PKAtomCFun *result = (PKAtomCFun *)pk_atom_alloc(lisp);

    result->header.type = PK_ATOMTY_CFUN;
    result->arity = cfun->arity;
    result->user_closure = cfun->user_closure;
    result->fun = cfun->fun;
    result->props = PK_HASHMAP_EMPTY;

    return result;
}

PKAtomLFun *pk_atom_lfun_reference(Pocket lisp, PKAtomLFun *original) {
    PKAtomLFun *result = (PKAtomLFun *)pk_atom_alloc(lisp);

    result->header.type = PK_ATOMTY_LFUN;
    result->type = PK_LFUNTY_REFERENCE;
    result->arity = original->arity;
    result->as.reference = original;
    result->props = PK_HASHMAP_EMPTY;

    return result;
}

PKAtomLFun *pk_atom_lfun_deref(PKAtomLFun *lfun) {
    if (lfun->type == PK_LFUNTY_REFERENCE) {
        return lfun->as.reference;
    } else {
        return lfun;
    }
}

PKAtom *pk_atom_lfun_put(Pocket lisp, PKAtomLFun *lfun, PKAtom *key, PKAtom *value) {
    return pk_atom_property_put(lisp, (PKAtom *)lfun, &lfun->props, key, value);
}

PKAtom *pk_atom_lfun_remove(Pocket lisp, PKAtomLFun *lfun, PKAtom *key) {
    return pk_atom_property_remove(lisp, &lfun->props, key);
}

PKAtom *pk_atom_lfun_get(Pocket lisp, PKAtomLFun *lfun, PKAtom *key) {
    return pk_atom_property_get(lisp, &lfun->props, key);
}

PKAtom *pk_atom_lfun_get_or(Pocket lisp, PKAtomLFun *lfun, PKAtom *key, PKAtom *or) {
    return pk_atom_property_get_or(lisp, &lfun->props, key, or);
}

bool pk_atom_lfun_is_property(Pocket lisp, PKAtomLFun *lfun, PKAtom *key) {
    return pk_atom_property_is_property(lisp, &lfun->props, key);
}

PKAtom *pk_atom_lfun_to_plist(Pocket lisp, PKAtomLFun *lfun) {
    return pk_atom_property_to_plist(lisp, &lfun->props);
}

PKAtom *pk_atom_lfun_put_plist(Pocket lisp, PKAtomLFun *lfun, PKAtom *plist) {
    return pk_atom_property_put_plist(lisp, (PKAtom *)lfun, &lfun->props, plist);
}

PKAtom *pk_atom_lfun_put_alist(Pocket lisp, PKAtomLFun *lfun, PKAtom *alist) {
    return pk_atom_property_put_alist(lisp, (PKAtom *)lfun, &lfun->props, alist);
}

PKAtom *pk_atom_lfun_to_alist(Pocket lisp, PKAtomLFun *lfun) {
    return pk_atom_properties_to_alist(lisp, &lfun->props);
}

PKAtom *pk_atom_lfun_properties_clear(Pocket lisp, PKAtomLFun *lfun) {
    return pk_atom_properties_clear(lisp, (PKAtom *)lfun, &lfun->props);
}

PKAtomString *pk_lfun_hexdump(Pocket lisp, PKAtomLFun *lfun) {
    PKAtomLFun *deref = pk_atom_lfun_deref(lfun);
    pk_writer_reset(lisp);
    
    pk_writer_string(lisp, pk_str("*~HEX-DUMP~*\n"));
    pk_writer_string(lisp, pk_str("SECTION-CODE:\n"));
    
    for (pk_u32 i = 0; i < deref->as.code.bc.length; ++i) {
        pk_writer_string(lisp, pk_str("["));
        pk_writer_u32(lisp, (pk_u32)i);
        pk_writer_string(lisp, pk_str("] => "));
        
        pk_u8 byte = deref->as.code.bc.e[i];
        PKStr ident = pk_ident_opcode(byte);
        pk_writer_string(lisp, ident);
        
        PK_OPCODE_TY ty = pk_opcode_ty(byte);
        pk_u32 osz = pk_opcode_operand_size(byte);

        if (osz > 0) {
            if (i + osz >= deref->as.code.bc.length) {
                pk_writer_reset(lisp);
                pk_writer_string(lisp, pk_str("pk_lfun_hexdump_: bytecode truncated, operand missing at offset "));
                pk_writer_u32(lisp, (pk_u32)(i));
                pk_writer_string(lisp, pk_str(" of "));
                pk_writer_u32(lisp, (pk_u32)(deref->as.code.bc.length));
                pk_error_writer(lisp);
                return &PK_ATOM_EMPTY_STRING;
            }
            pk_u32 data = 0;
            if (osz == 1) {
                data = deref->as.code.bc.e[i + 1];
            } else if (osz == 2) {
                data = pk_bytes_read_u16(deref->as.code.bc.e, i + 1);
            } else {
                data = pk_bytes_read_u32(deref->as.code.bc.e, i + 1);
            }
            i += osz;

            if (ty == PK_OPCODE_TY_LOAD) {
                if (data >= deref->as.code.atoms.length) {
                    pk_writer_reset(lisp);
                    pk_writer_string(lisp, pk_str("pk_lfun_hexdump_: bad atom index "));
                    pk_writer_u32(lisp, (pk_u32)(data));
                    pk_error_writer(lisp);
                    return &PK_ATOM_EMPTY_STRING;
                }
                PKAtom *atom = deref->as.code.atoms.e[data];
                pk_writer_string(lisp, pk_str(" => "));
                pk_writer_atom_with_error_rules(lisp, atom);
            } else {
                pk_writer_string(lisp, pk_str(" => "));
                pk_writer_u32(lisp, (pk_u32)data);
            }
        }
        pk_writer_newline(lisp);
    }

    pk_writer_newline(lisp);
    
    pk_writer_string(lisp, pk_str("SECTION-DATA:\n"));
    for (pk_u32 i = 0; i < deref->as.code.atoms.length; ++i) {
        pk_writer_atom_with_error_rules(lisp, deref->as.code.atoms.e[i]);
        pk_writer_newline(lisp);
    }
    
    pk_writer_newline(lisp);

    PKAtomString *result = pk_atom_string(lisp, pk_writer_str(lisp));
    pk_writer_reset(lisp);
    return result;
}

PKAtomString *pk_atom_hexdump(Pocket lisp, PKAtom *atom) {
    // TODO: function lookup utility;
    PKAtom *a = atom;
    if (pk_atom_is_symbol(a)) {
        a = pk_env_fetch_or_undefined(lisp, PK_ENV_FUN, (PKAtomSymbol *)a);
        if (pk_atom_is_undefined(a)) {
            PKStr name = ((PKAtomSymbol *)atom)->name->str;
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_hexdump: undefined function "));
            pk_writer_string(lisp, (PKStr){.c = (char *)(name.c), .length = (pk_u32)((int)name.length)});
            pk_error_writer(lisp);
            return &PK_ATOM_EMPTY_STRING;
        }
    }
    return pk_lfun_hexdump(lisp, pk_atom_assert_lfun_or_lmacro(lisp, a));
}

bool pk_atom_is_cfun(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_CFUN;
}

bool pk_atom_is_lfun(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_LFUN;
}

bool pk_atom_is_function(PKAtom *atom) {
    return pk_atom_is_cfun(atom) || pk_atom_is_lfun(atom);
}

PKAtomLFun *pk_atom_assert_lfun(Pocket lisp, PKAtom *atom) {
    if (!pk_atom_is_lfun(atom)) {
        PKStr ty = pk_ident_atomty(atom->header.type);
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("pk_atom_assert_lfun: expected a lfun, got "));
        pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (pk_u32)((int)ty.length)});
        pk_error_writer(lisp);
    }
    return (PKAtomLFun *)atom;
}

PKAtomLFun *pk_atom_assert_lfun_or_lmacro(Pocket lisp, PKAtom *atom) {
    return pk_atom_assert_lfun(lisp, atom);
}

PKAtomCFun *pk_atom_assert_cfun(Pocket lisp, PKAtom *atom) {
    if (!pk_atom_is_cfun(atom)) {
        PKStr ty = pk_ident_atomty(atom->header.type);
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("pk_atom_assert_cfun: expected a cfun, got "));
        pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (pk_u32)((int)ty.length)});
        pk_error_writer(lisp);
    }
    return (PKAtomCFun *)atom;
}
