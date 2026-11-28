#include "pocket_internals.h"

#define pk_vat(vm_) ((vm_)->op)

PKVM pk_vm_init(PKAtom *lfun, size_t save) {
    return (PKVM) {
        .lfun = lfun,
        .save = save,
        .curr = 0,
        .op = lfun->lfun.bc.e[0],
        .opcode = PK_OP_ILLEGAL,
        .finished = false,
    };
}

void pk_vm_inc(Pocket lisp, PKVM *vm) {
    vm->curr += 1;
    if (vm->curr >= vm->lfun->lfun.bc.length) {
        vm->op = PK_OP_ILLEGAL;
        pk_errors(lisp, pk_str("vm out of bounds"));
    }
    vm->op = vm->lfun->lfun.bc.e[vm->curr];
}

void pk_vm_jmp(Pocket lisp, PKVM *vm, pk_u8 jmp) {
    vm->curr += jmp;
    if (vm->curr >= vm->lfun->lfun.bc.length) {
        vm->op = PK_OP_ILLEGAL;
        pk_errors(lisp, pk_str("vm out of bounds"));
    }
    vm->op = vm->lfun->lfun.bc.e[vm->curr];
}

void pk_vm_jmp_back(Pocket lisp, PKVM *vm, pk_u8 jmp) {
    if (jmp > vm->curr) {
        vm->op = PK_OP_ILLEGAL;
        pk_errors(lisp, pk_str("vm out of bounds"));
    }

    vm->curr -= jmp;
    vm->op = vm->lfun->lfun.bc.e[vm->curr];
}

PKAtom *pk_vm_get_atom(Pocket lisp, PKVM *vm, pk_u8 byte) {
    if (byte >= vm->lfun->lfun.atoms.length) {
        pk_errors(lisp, pk_str("bad atom index"));
        return &PK_ATOM_NIL;
    }
    return vm->lfun->lfun.atoms.e[byte];
}

void pk_vm_op_let(Pocket lisp, PKVM *vm, PK_ENV env) {
    pk_vm_inc(lisp, vm);

    size_t let = (size_t)pk_vat(vm);
    PKAtoms slice = pk_stack_slice_down(lisp, let * 2);

    for (size_t i = 0; i < let; ++i) {
        PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, slice.e[i + let]);
        (void)pk_env_let(lisp, env, symbol, slice.e[i]);
    }

    pk_stack_pop_unchecked(lisp, let * 2);

    pk_vm_inc(lisp, vm);
}

void pk_vm_op_get(Pocket lisp, PKVM *vm, PK_ENV env) {
    pk_vm_inc(lisp, vm);

    PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, pk_vm_get_atom(lisp, vm, pk_vat(vm)));
    pk_stack_push(lisp, pk_env_fetch_strict(lisp, env, symbol));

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

void pk_vm_op_exec(Pocket lisp, PKVM *vm) {
    vm->opcode = vm->op;
    switch (vm->op) {
        case PK_OP_ILLEGAL: {
            pk_errors(lisp, pk_str("illegal op: 0"));
            return;
        }
        case PK_OP_NOP: {
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LOAD: {
            pk_vm_inc(lisp, vm);
            // So we cannot mutate the data stored in the bytecode.
            PKAtom *new = pk_atom_clone(lisp, pk_vm_get_atom(lisp, vm, pk_vat(vm)));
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
        case PK_OP_CALL: {
            pk_vm_inc(lisp, vm);
            (void)pk_funcall(lisp, PK_CALL_FUN, pk_vat(vm));
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_BLOCK_BEGIN: {
            pk_frame_push(lisp, (PKAtom *)lisp->cache.progn, 0);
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
            pk_vm_inc(lisp, vm);
            PKAtom *atom = pk_stack_head(lisp);
            if (pk_atom_is_nil(atom)) {
                pk_vm_jmp(lisp, vm, pk_vat(vm));
            } else {
                pk_vm_inc(lisp, vm);
            }
            return;
        }
        case PK_OP_JMP_WHEN: {
            pk_vm_inc(lisp, vm);
            PKAtom *atom = pk_stack_head(lisp);
            if (!pk_atom_is_nil(atom)) {
                pk_vm_jmp(lisp, vm, pk_vat(vm));
            } else {
                pk_vm_inc(lisp, vm);
            }
            return;
        }
        case PK_OP_JMP: {
            pk_vm_inc(lisp, vm);
            pk_vm_jmp(lisp, vm, pk_vat(vm));
            return;
        }
        case PK_OP_JMP_BACK: {
            pk_vm_inc(lisp, vm);
            pk_vm_jmp_back(lisp, vm, pk_vat(vm));
            return;
        }
        case PK_OP_LET: {
            pk_vm_op_let(lisp, vm, PK_ENV_VAR);
            return;
        }
        case PK_OP_FLET: {
            pk_vm_op_let(lisp, vm, PK_ENV_FUN);
            return;
        }
        case PK_OP_FETCH: {
            pk_vm_op_get(lisp, vm, PK_ENV_VAR);
            return;
        }
        case PK_OP_FFETCH: {
            pk_vm_op_get(lisp, vm, PK_ENV_FUN);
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
        case PK_OP_MAKE_LIST: {
            pk_vm_inc(lisp, vm);
            pk_stack_op_list(lisp, pk_vat(vm));
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MAKE_LIST_PACKED: {
            pk_vm_inc(lisp, vm);
            pk_stack_op_list_packed(lisp, pk_vat(vm));
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_MERGE_LISTS: {
            pk_vm_inc(lisp, vm);
            pk_stack_op_list_merge(lisp, pk_vat(vm));
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_STRCAT: {
            pk_vm_inc(lisp, vm);
            pk_stack_op_strcat(lisp, pk_vat(vm));
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_DIG: {
            pk_vm_inc(lisp, vm);
            pk_stack_op_dig(lisp, pk_vat(vm));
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
            pk_frame_push(lisp, &PK_ATOM_NIL, 0);
            pk_frame_mode_set_protect(lisp);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_PROTECT_END: {
            pk_frame_return_push(lisp);
            pk_vm_inc(lisp, vm);
            return;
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
        case PK_OP_POPN: {
            pk_vm_inc(lisp, vm);
            size_t n = (size_t)pk_vat(vm);
            pk_popn(lisp, n);
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_SWAP: {
            PKAtoms slice = pk_stack_slice(lisp);
            if (slice.length < 2) {
                pk_errors(lisp, pk_str("cannot swap elements of stack with a length less than two"));
                return;
            }
            PKAtom *temp = slice.e[0];
            slice.e[0] = slice.e[1];
            slice.e[1] = temp;
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LIST_POP: {
            PKAtoms slice = pk_stack_slice(lisp);
            if (slice.length == 0) {
                pk_errors(lisp, pk_str("stack empty"));
                return;
            }
            size_t index = slice.length - 1;
            PKAtomCons *atom = pk_atom_assert_cons(lisp, slice.e[index]);
            slice.e[index] = atom->cdr;
            pk_stack_push(lisp, atom->car);
            
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LIST_POP_OPTIONAL: {
            PKAtoms slice = pk_stack_slice(lisp);
            if (slice.length == 0) {
                pk_errors(lisp, pk_str("stack empty"));
                return;
            }
            size_t index = slice.length - 1;
            PKAtom *atom = slice.e[index];
            switch (atom->header.type) {
                case PK_ATOMTY_CONS: {
                    slice.e[index] = atom->cons.cdr;
                    pk_stack_push(lisp, atom->cons.car);
                    break;
                }
                case PK_ATOMTY_NIL: {
                    pk_push_nil(lisp);
                    break;
                }
                default: {
                    pk_error_type2(lisp, atom, PK_TYPE_CONS, PK_TYPE_NIL);
                    break;
                }
            }
            pk_vm_inc(lisp, vm);
            return;
        }
        case PK_OP_LIST_POP_REST: {
            PKAtoms slice = pk_stack_slice(lisp);
            if (slice.length == 0) {
                pk_errors(lisp, pk_str("stack empty"));
                return;
            }
            size_t index = slice.length - 1;
            PKAtomCons *atom = pk_atom_assert_cons(lisp, slice.e[index]);
            pk_stack_push(lisp, atom->cdr);
            
            pk_vm_inc(lisp, vm);
            return;
        }
        default: {
            pk_errorf(lisp, "illegal op: %u", vm->op);
            return;
        }
    }
}

void pk_vm_exec(Pocket lisp, PKVM *vm) {
    while (!vm->finished) {
        pk_vm_op_exec(lisp, vm);
    }
}
