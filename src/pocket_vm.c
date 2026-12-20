#include "pocket_internals.h"

#define pk_vat(vm_) ((vm_)->op)

PKVM pk_vm_init(PKAtomLFun *lfun) {
    PKLFunCode code = lfun->code;
    return (PKVM) {
        .lfun = lfun,
        .code = code,
        .curr = 0,
        .op = code.bc.e[0],
        .finished = false,
    };
}

void pk_vm_inc(Pocket lisp, PKVM *vm) {
    vm->curr += 1;
    if (vm->curr >= vm->code.bc.length) {
        vm->op = PK_OP_ILLEGAL;
        pk_errors(lisp, pk_str("vm out of bounds"));
    }
    vm->op = vm->code.bc.e[vm->curr];
}

pk_u32 pk_vm_read_u16(Pocket lisp, PKVM *vm) {
    if (vm->curr + 2 >= vm->code.bc.length) {
        pk_errors(lisp, pk_str("vm out of bounds"));
        return 0;
    }
    pk_u32 v = pk_bytes_read_u16(vm->code.bc.e, vm->curr + 1);
    vm->curr += 2;
    vm->op = vm->code.bc.e[vm->curr];
    return v;
}

pk_u32 pk_vm_read_u32(Pocket lisp, PKVM *vm) {
    if (vm->curr + 4 >= vm->code.bc.length) {
        pk_errors(lisp, pk_str("vm out of bounds"));
        return 0;
    }
    pk_u32 v = (pk_u32)pk_bytes_read_u32(vm->code.bc.e, vm->curr + 1);
    vm->curr += 4;
    vm->op = vm->code.bc.e[vm->curr];
    return v;
}

pk_u32 pk_vm_read_operand(Pocket lisp, PKVM *vm, pk_u32 width) {
    if (width == 1) {
        pk_vm_inc(lisp, vm);
        return (pk_u32)pk_vat(vm);
    } else if (width == 2) {
        return pk_vm_read_u16(lisp, vm);
    } else {
        return pk_vm_read_u32(lisp, vm);
    }
}

void pk_vm_jmp(Pocket lisp, PKVM *vm, pk_u32 jmp) {
    vm->curr += jmp;
    if (vm->curr >= vm->code.bc.length) {
        vm->op = PK_OP_ILLEGAL;
        pk_errors(lisp, pk_str("vm out of bounds"));
    }
    vm->op = vm->code.bc.e[vm->curr];
}

void pk_vm_jmp_back(Pocket lisp, PKVM *vm, pk_u32 jmp) {
    if (jmp > vm->curr) {
        vm->op = PK_OP_ILLEGAL;
        pk_errors(lisp, pk_str("vm out of bounds"));
    }

    vm->curr -= jmp;
    vm->op = vm->code.bc.e[vm->curr];
}

PKAtom *pk_vm_get_atom(Pocket lisp, PKVM *vm, pk_u32 byte) {
    if (byte >= vm->code.atoms.length) {
        pk_errors(lisp, pk_str("bad atom index"));
        return &PK_ATOM_NIL;
    }
    return vm->code.atoms.e[byte];
}

void pk_vm_op_let(Pocket lisp, PKVM *vm, PK_ENV env, pk_u32 width) {
    pk_u32 offset = pk_vm_read_operand(lisp, vm, width) + 1;
    
    PKAtoms slice = pk_stack_slice(lisp);
    if (offset >= slice.length) {
        pk_errors(lisp, pk_str("stack let underflow"));
        return;
    }
    
    PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, slice.e[slice.length - 1]);
    PKAtom *value = slice.e[pk_index_relative(offset, slice.length)];
    (void)pk_env_let(lisp, env, symbol, value, NULL);
    
    pk_stack_pop_unchecked(lisp, 1);

    pk_vm_inc(lisp, vm);
}

void pk_vm_op_get(Pocket lisp, PKVM *vm, PK_ENV env, pk_u32 width) {
    pk_u32 idx = pk_vm_read_operand(lisp, vm, width);
    PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, pk_vm_get_atom(lisp, vm, idx));
    pk_stack_push(lisp, pk_env_fetch(lisp, env, symbol));
    pk_vm_inc(lisp, vm);
}

void pk_vm_op_set(Pocket lisp, PKVM *vm, PK_ENV env) {
    pk_vm_inc(lisp, vm);

    PKAtoms slice = pk_stack_slice_down(lisp, 2);

    PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, slice.e[0]);
    (void)pk_env_set(lisp, env, symbol, slice.e[1]);

    pk_stack_pop_unchecked(lisp, 1);
    lisp->stack.e[lisp->stack.count - 1] = slice.e[1];
}

void pk_vm_op_let_environment(Pocket lisp, PKVM *vm) {
    PKAtoms slice = pk_stack_slice_down(lisp, 2);
    PKAtom *var_object = slice.e[0];
    PKAtom *fun_object = slice.e[1];

    pk_stack_pop_unchecked(lisp, 2);
    pk_frame_push(lisp, (PKAtom *)lisp->cache.let_environment, &PK_ATOM_NIL, 0);
    pk_env_let_object(lisp, PK_ENV_VAR, var_object);
    pk_env_let_object(lisp, PK_ENV_FUN, fun_object);

    pk_vm_inc(lisp, vm);
}

void pk_vm_op_exec(Pocket lisp, PKVM *vm) {
    switch (vm->op) {
        case PK_OP_ILLEGAL: {
            pk_errors(lisp, pk_str("illegal op: 0"));
            return;
        }
        case PK_OP_NOP: {
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LOAD_U8: {
            pk_u32 idx = pk_vm_read_operand(lisp, vm, 1);
            PKAtom *new = pk_atom_clone(lisp, pk_vm_get_atom(lisp, vm, idx));
            pk_stack_push(lisp, new);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LOAD_U16: {
            pk_u32 idx = pk_vm_read_operand(lisp, vm, 2);
            PKAtom *new = pk_atom_clone(lisp, pk_vm_get_atom(lisp, vm, idx));
            pk_stack_push(lisp, new);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LOAD_U32: {
            pk_u32 idx = pk_vm_read_operand(lisp, vm, 4);
            PKAtom *new = pk_atom_clone(lisp, pk_vm_get_atom(lisp, vm, idx));
            pk_stack_push(lisp, new);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LOAD_NIL: {
            pk_push_nil(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LOAD_TRUE: {
            pk_push_true(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LOAD_NUMBER_U8: {
            pk_vm_inc(lisp, vm);
            pk_stack_push(lisp, (PKAtom *)pk_atom_byte(lisp, pk_vat(vm)));
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_CALL_U8: {
            pk_u32 nargs = pk_vm_read_operand(lisp, vm, 1);
            (void)pk_funcall(lisp, PK_CALL_FUN, nargs);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_CALL_U16: {
            pk_u32 nargs = pk_vm_read_operand(lisp, vm, 2);
            (void)pk_funcall(lisp, PK_CALL_FUN, nargs);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_CALL_U32: {
            pk_u32 nargs = pk_vm_read_operand(lisp, vm, 4);
            (void)pk_funcall(lisp, PK_CALL_FUN, nargs);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_BLOCK_BEGIN: {
            pk_frame_push(lisp, (PKAtom *)lisp->cache.progn, &PK_ATOM_NIL, 0);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_BLOCK_END: {
            pk_frame_return_push(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_BLOCK_CLEAR: {
            pk_frame_clear(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_BLOCK_POP: {
            pk_frame_unwind(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_JMP_UNLESS: {
            pk_u32 jmp = pk_vm_read_operand(lisp, vm, 2);
            PKAtom *atom = pk_stack_head(lisp);
            if (pk_atom_is_nil(atom)) {
                pk_vm_jmp(lisp, vm, jmp - 1);
            } else {
                pk_vm_inc(lisp, vm);
            }
            return;
        }
        case PK_OP_JMP_WHEN: {
            pk_u32 jmp = pk_vm_read_operand(lisp, vm, 2);
            PKAtom *atom = pk_stack_head(lisp);
            if (!pk_atom_is_nil(atom)) {
                pk_vm_jmp(lisp, vm, jmp - 1);
            } else {
                pk_vm_inc(lisp, vm);
            }
            return;
        }
        case PK_OP_JMP: {
            pk_u32 jmp = pk_vm_read_operand(lisp, vm, 2);
            pk_vm_jmp(lisp, vm, jmp - 1);
            return;
        }
        case PK_OP_JMP_BACK: {
            pk_u32 jmp = pk_vm_read_operand(lisp, vm, 2);
            pk_vm_jmp_back(lisp, vm, jmp + 1);
            return;
        }
        case PK_OP_LET_U8: {
            pk_vm_op_let(lisp, vm, PK_ENV_VAR, 1);
            return;
        }
        case PK_OP_LET_U16: {
            pk_vm_op_let(lisp, vm, PK_ENV_VAR, 2);
            return;
        }
        case PK_OP_LET_U32: {
            pk_vm_op_let(lisp, vm, PK_ENV_VAR, 4);
            return;
        }
        case PK_OP_FLET_U8: {
            pk_vm_op_let(lisp, vm, PK_ENV_FUN, 1);
            return;
        }
        case PK_OP_FLET_U16: {
            pk_vm_op_let(lisp, vm, PK_ENV_FUN, 2);
            return;
        }
        case PK_OP_FLET_U32: {
            pk_vm_op_let(lisp, vm, PK_ENV_FUN, 4);
            return;
        }
        case PK_OP_LET_ENVIRONMENT: {
            pk_vm_op_let_environment(lisp, vm);
            return;
        }
        case PK_OP_FETCH_U8: {
            pk_vm_op_get(lisp, vm, PK_ENV_VAR, 1);
            return;
        }
        case PK_OP_FETCH_U16: {
            pk_vm_op_get(lisp, vm, PK_ENV_VAR, 2);
            return;
        }
        case PK_OP_FETCH_U32: {
            pk_vm_op_get(lisp, vm, PK_ENV_VAR, 4);
            return;
        }
        case PK_OP_FFETCH_U8: {
            pk_vm_op_get(lisp, vm, PK_ENV_FUN, 1);
            return;
        }
        case PK_OP_FFETCH_U16: {
            pk_vm_op_get(lisp, vm, PK_ENV_FUN, 2);
            return;
        }
        case PK_OP_FFETCH_U32: {
            pk_vm_op_get(lisp, vm, PK_ENV_FUN, 4);
            return;
        }
        case PK_OP_SET_VAR: {
            pk_vm_op_set(lisp, vm, PK_ENV_VAR);
            return;
        }
        case PK_OP_SET_FUN: {
            pk_vm_op_set(lisp, vm, PK_ENV_FUN);
            return;
        }
        case PK_OP_MAKE_LIST_U8: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 1);
            pk_stack_op_list(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MAKE_LIST_U16: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 2);
            pk_stack_op_list(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MAKE_LIST_U32: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 4);
            pk_stack_op_list(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MAKE_LIST_PACKED_U8: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 1);
            pk_stack_op_list_packed(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MAKE_LIST_PACKED_U16: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 2);
            pk_stack_op_list_packed(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MAKE_LIST_PACKED_U32: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 4);
            pk_stack_op_list_packed(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MERGE_LISTS_U8: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 1);
            pk_stack_op_list_merge(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MERGE_LISTS_U16: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 2);
            pk_stack_op_list_merge(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MERGE_LISTS_U32: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 4);
            pk_stack_op_list_merge(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_STRCAT_U8: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 1);
            pk_stack_op_strcat(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_STRCAT_U16: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 2);
            pk_stack_op_strcat(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_STRCAT_U32: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 4);
            pk_stack_op_strcat(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_DUPE_U8: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 1);
            pk_stack_op_dupe(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_DUPE_U16: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 2);
            pk_stack_op_dupe(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_DUPE_U32: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 4);
            pk_stack_op_dupe(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_CAR: {
            pk_vm_inc(lisp, vm);
            pk_stack_op_car(lisp);
            return;
        }
        case PK_OP_CAR_STRICT: {
            pk_vm_inc(lisp, vm);
            pk_stack_op_car_strict(lisp);
            return;
        }
        case PK_OP_CDR: {
            pk_vm_inc(lisp, vm);
            pk_stack_op_cdr(lisp);
            return;
        }
        case PK_OP_CDR_STRICT: {
            pk_vm_inc(lisp, vm);
            pk_stack_op_cdr_strict(lisp);
            return;
        }
        case PK_OP_PROTECT_BEGIN: {
            pk_frame_push(lisp, &PK_ATOM_NIL, &PK_ATOM_NIL, 0);
            pk_frame_mode_set_protect(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_PROTECT_END: {
            pk_frame_return_push(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_UNWIND_PROTECT_BEGIN: {
            pk_frame_push(lisp, (PKAtom *)lisp->cache.unwind_protect, &PK_ATOM_NIL, 0);
            pk_push_nil(lisp);
            pk_push_nil(lisp);
            pk_frame_mode_set_protect(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_UNWIND_PROTECT_CALL: {
            PK_RES res = pk_int_funcall(lisp, PK_CALL_FUN, 0);
            if (res == PK_YIELDED) {
                PKAtom *type = pk_env_fetch_or_nil(lisp, PK_ENV_VAR, lisp->cache.throw_type);
                PKAtom *value = pk_env_fetch_or_nil(lisp, PK_ENV_VAR, lisp->cache.throw_value);
                PKAtoms slice = pk_stack_slice(lisp);
                slice.e[0] = type;
                slice.e[1] = value;
            }
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_UNWIND_PROTECT_END: {
            PKAtoms slice = pk_stack_slice(lisp);
            PKAtom *type = slice.e[0];
            PKAtom *value = slice.e[1];
            PKAtom *result = slice.e[2];

            if (!pk_atom_is_nil(type)) {
                pk_frame_unwind(lisp);
                pk_jmp_trigger(lisp, type, value);
                return;
            } else {
                pk_frame_return_atom(lisp, result);
                pk_vm_inc(lisp, vm);
                return;
            }
        }
        case PK_OP_RET: {
            vm->finished = true;
            return;
        }
        case PK_OP_POP: {
            pk_pop(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_POPN_U8: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 1);
            pk_popn(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_POPN_U16: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 2);
            pk_popn(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_POPN_U32: {
            pk_u32 n = pk_vm_read_operand(lisp, vm, 4);
            pk_popn(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_SWAP: {
            pk_stack_op_swap(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LIST_POP: {
            pk_stack_op_list_pop(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LIST_POP_OPTIONAL: {
            pk_stack_op_list_pop_optional(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LIST_POP_REST: {
            pk_stack_op_list_pop_rest(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_KEYWORDS_U8: {
            pk_u32 idx = pk_vm_read_operand(lisp, vm, 1);
            PKAtom *descriptor = pk_vm_get_atom(lisp, vm, idx);
            pk_stack_op_keywords(lisp, descriptor);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_KEYWORDS_U16: {
            pk_u32 idx = pk_vm_read_operand(lisp, vm, 2);
            PKAtom *descriptor = pk_vm_get_atom(lisp, vm, idx);
            pk_stack_op_keywords(lisp, descriptor);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_KEYWORDS_U32: {
            pk_u32 idx = pk_vm_read_operand(lisp, vm, 4);
            PKAtom *descriptor = pk_vm_get_atom(lisp, vm, idx);
            pk_stack_op_keywords(lisp, descriptor);
            pk_vm_inc(lisp, vm);
            return;
        }
        default: {
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("illegal op: "));
            pk_writer_size_t(lisp, vm->op);
            pk_error_writer(lisp);
            return;
        }
    }
}

void pk_vm_exec(Pocket lisp, PKVM *vm) {
    while (!vm->finished) {
        pk_vm_op_exec(lisp, vm);
    }
}
