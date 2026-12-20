#include "pocket_internals.h"
#include "pocket_std.h"

typedef struct PKFunLoad_ {
    PKStr symbol;
    PKFun fun;
    pk_u8 args;
    PK_ARITY arity;
    pk_u8 options;
} PKFunLoad;

void pk_fun_stub(void *user_closure, Pocket lisp) {
    (void)user_closure;
    (void)lisp;
}

void pk_fun_identity(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_dupe(lisp, 1);
}

void pk_fun_and(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_stack_push(lisp, pk_atom_logic_and(lisp, slice));
}

void pk_fun_or(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_stack_push(lisp, pk_atom_logic_or(lisp, slice));
}

void pk_fun_nil(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_nil(lisp);
}

void pk_fun_add(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_add_vec(lisp, slice));
}

void pk_fun_sub(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_sub_vec(lisp, slice));
}

void pk_fun_mul(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_mul_vec(lisp, slice));
}

void pk_fun_div(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_div_vec(lisp, slice));
}

void pk_fun_mod(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_mod(lisp, 1, 2);
}

void pk_fun_eq(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_push_bool(lisp, pk_atom_eq_atoms(lisp, slice));
}

void pk_fun_struct_eq(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_push_bool(lisp, pk_atom_struct_eq_atoms(lisp, slice));
}

void pk_fun_object_eq(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_push_bool(lisp, pk_atom_object_eq_atoms(lisp, slice));
}

void pk_fun_lt(void *user_closure, Pocket lisp) {
    (void)user_closure;
    int top = pk_top(lisp);
    for (int i = 1; i < top; ++i) {
        if (!pk_lt(lisp, i, i + 1)) {
            pk_push_bool(lisp, false);
            return;
        }
    }
    pk_push_bool(lisp, true);
}

void pk_fun_lte(void *user_closure, Pocket lisp) {
    (void)user_closure;
    int top = pk_top(lisp);
    for (int i = 1; i < top; ++i) {
        if (!pk_lte(lisp, i, i + 1)) {
            pk_push_bool(lisp, false);
            return;
        }
    }
    pk_push_bool(lisp, true);
}

void pk_fun_gt(void *user_closure, Pocket lisp) {
    (void)user_closure;
    int top = pk_top(lisp);
    for (int i = 1; i < top; ++i) {
        if (!pk_gt(lisp, i, i + 1)) {
            pk_push_bool(lisp, false);
            return;
        }
    }
    pk_push_bool(lisp, true);
}

void pk_fun_gte(void *user_closure, Pocket lisp) {
    (void)user_closure;
    int top = pk_top(lisp);
    for (int i = 1; i < top; ++i) {
        if (!pk_gte(lisp, i, i + 1)) {
            pk_push_bool(lisp, false);
            return;
        }
    }
    pk_push_bool(lisp, true);
}

void pk_fun_sin(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_sin(lisp, number));
}

void pk_fun_cos(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_cos(lisp, number));
}

void pk_fun_tan(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_tan(lisp, number));
}

void pk_fun_exp(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_exp(lisp, number));
}

void pk_fun_log(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_log(lisp, number));
}

void pk_fun_asin(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_asin(lisp, number));
}

void pk_fun_acos(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_acos(lisp, number));
}

void pk_fun_atan(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_atan(lisp, number));
}

void pk_fun_sqrt(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_sqrt(lisp, number));
}

void pk_fun_floor(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_floor(lisp, number));
}

void pk_fun_ceil(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_ceil(lisp, number));
}

void pk_fun_truncate(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_truncate(lisp, number));
}

void pk_fun_round(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_round(lisp, number));
}

void pk_fun_is_infinite(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_number_is_infinite(lisp, number));
}

void pk_fun_is_nan(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_number_is_nan(lisp, number));
}

void pk_fun_is_zero(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_number_is_zero(lisp, number));
}

void pk_fun_is_positive(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_number_is_positive(lisp, number));
}

void pk_fun_is_negative(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_number_is_negative(lisp, number));
}

void pk_fun_is_odd(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_number_is_odd(lisp, number));
}

void pk_fun_is_even(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_number_is_even(lisp, number));
}

void pk_fun_floor_div(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *lhs = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    PKAtomNumber *rhs = pk_atom_assert_number(lisp, pk_stack_get(lisp, 2));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_floor_div(lisp, lhs, rhs));
}

void pk_fun_floor_remainder(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *lhs = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    PKAtomNumber *rhs = pk_atom_assert_number(lisp, pk_stack_get(lisp, 2));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_floor_remainder(lisp, lhs, rhs));
}

void pk_fun_truncate_div(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *lhs = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    PKAtomNumber *rhs = pk_atom_assert_number(lisp, pk_stack_get(lisp, 2));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_truncate_div(lisp, lhs, rhs));
}

void pk_fun_truncate_remainder(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *lhs = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    PKAtomNumber *rhs = pk_atom_assert_number(lisp, pk_stack_get(lisp, 2));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_truncate_remainder(lisp, lhs, rhs));
}

void pk_fun_max(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_max_vec(lisp, slice));
}

void pk_fun_min(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_min_vec(lisp, slice));
}

void pk_fun_lerp(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *from = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    PKAtomNumber *to = pk_atom_assert_number(lisp, pk_stack_get(lisp, 2));
    PKAtomNumber *time = pk_atom_assert_number(lisp, pk_stack_get(lisp, 3));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_lerp(lisp, from, to, time));
}

void pk_fun_clamp(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    PKAtomNumber *min = pk_atom_assert_number(lisp, pk_stack_get(lisp, 2));
    PKAtomNumber *max = pk_atom_assert_number(lisp, pk_stack_get(lisp, 3));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_clamp(lisp, number, min, max));
}

void pk_fun_wrap(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomNumber *number = pk_atom_assert_number(lisp, pk_stack_get(lisp, 1));
    PKAtomNumber *min = pk_atom_assert_number(lisp, pk_stack_get(lisp, 2));
    PKAtomNumber *max = pk_atom_assert_number(lisp, pk_stack_get(lisp, 3));
    pk_stack_push(lisp, (PKAtom *)pk_atom_number_wrap(lisp, number, min, max));
}

void pk_fun_cons(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_cons(lisp, 1, 2);
}

void pk_fun_list(void *user_closure, Pocket lisp) {
    (void)user_closure;
    int top = pk_top(lisp);
    if (top == 0) {
        pk_push_nil(lisp);
    } else {
        pk_list(lisp, 1, top);
    }
}

void pk_fun_car(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_car(lisp, 1, 2);
}

void pk_fun_cdr(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_cdr(lisp, 1, 2);
}

void pk_fun_assoc(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_assoc(lisp, 1, 2);
}

void pk_fun_car_strict(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_car_strict(lisp, 1);
}

void pk_fun_cdr_strict(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_cdr_strict(lisp, 1);
}

void pk_fun_set_car(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_car_strict(lisp, 1);
    pk_set_car(lisp, 1, 2);
}

void pk_fun_set_cdr(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_cdr_strict(lisp, 1);
    pk_set_cdr(lisp, 1, 2);
}

void pk_fun_clone(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_clone(lisp, 1);
}

void pk_fun_is_circular(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_is_circular(lisp, 1));
}

void pk_fun_set(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_set(lisp, PK_ENV_VAR, 1, 2);
}

void pk_fun_fset(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_set(lisp, PK_ENV_FUN, 1, 2);
}

void pk_fun_fetch(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_fetch(lisp, PK_ENV_VAR, 1);
}

void pk_fun_fetch_or(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_fetch_or(lisp, PK_ENV_VAR, 1, 2);
}

void pk_fun_ffetch(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_fetch(lisp, PK_ENV_FUN, 1);
}

void pk_fun_ffetch_or(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_fetch_or(lisp, PK_ENV_FUN, 1, 2);
}

void pk_fun_bound(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_is_bound(lisp, PK_ENV_VAR, 1));
}

void pk_fun_fbound(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_is_bound(lisp, PK_ENV_FUN, 1));
}

void pk_fun_unbind(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_unbind(lisp, PK_ENV_VAR, 1);
    pk_push_nil(lisp);
}

void pk_fun_funbind(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_unbind(lisp, PK_ENV_FUN, 1);
    pk_push_nil(lisp);
}

void pk_fun_list_vars(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_list_vars(lisp);
}

void pk_fun_list_funs(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_list_funs(lisp);
}

void pk_fun_list_symbols(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_list_symbols(lisp);
}

void pk_fun_funcatch(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, pk_stack_get(lisp, 1));
    pk_frame_mode_set_catch(lisp, symbol);
    (void)pk_funcall(lisp, PK_CALL_FUN, 0);
}

void pk_fun_propagate(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_propagate(lisp);
}

void pk_fun_throw(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_throw(lisp, 1, 2);
}

void pk_fun_error(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_error(lisp, 1);
}

void pk_fun_hexdump(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_hexdump(lisp, 1);
}

void pk_fun_stacktrace(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stacktrace(lisp, 1);
}

void pk_fun_parse_expr(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_parse(lisp, 1, PK_MODE_EXPRESSION);
}

void pk_fun_parse_exprlist(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_parse(lisp, 1, PK_MODE_EXPRLIST);
}

void pk_fun_parse_data_expr(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_parse_data(lisp, 1, PK_MODE_EXPRESSION);
}

void pk_fun_parse_data_exprlist(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_parse_data(lisp, 1, PK_MODE_EXPRLIST);
}

void pk_fun_apply(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_atom_apply(lisp, PK_CALL_FUN, slice.e[0], pk_atoms_slice(slice, 1));
}

void pk_fun_macro_apply(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_apply(lisp, PK_CALL_MACRO, 1, 2);
}

void pk_fun_funcall(void *user_closure, Pocket lisp) {
    int top = pk_top(lisp);
    (void)user_closure;
    if (top == 1) {
        pk_push_nil(lisp);
        pk_apply(lisp, PK_CALL_FUN, 1, 2);
    } else {
        pk_list(lisp, 2, top);
        pk_apply(lisp, PK_CALL_FUN, 1, -1);
    }
}

void pk_fun_eval(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_eval(lisp, 1, PK_MODE_EXPRESSION);
}

void pk_fun_evlist(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_eval(lisp, 1, PK_MODE_EXPRLIST);
}

void pk_fun_compile(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtom *atom = pk_stack_get(lisp, 1);
    pk_atom_compile(lisp, PK_CALL_FUN, atom, PK_MODE_EXPRESSION);
}

void pk_fun_print(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_print(lisp, 1);
}

void pk_fun_princ(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_princ(lisp, 1);
}

void pk_fun_puts(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_atom_puts_many(lisp, pk_stack_slice(lisp));
    pk_push_nil(lisp);
}

void pk_fun_format(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_format(lisp, 1);
}

void pk_fun_pp(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_atom_pp(lisp, pk_stack_get(lisp, 1));
}

void pk_fun_pp_str(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_atom_pp_string(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_macroexpand1(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_macroexpand1(lisp, 1);
}

void pk_fun_macroexpand(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_macroexpand(lisp, 1);
}

void pk_fun_read_user_input(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_fs_read_user_input(lisp));
}

void pk_fun_file_read_string(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_fs_file_read_string(lisp, pk_atom_assert_string(lisp, pk_stack_get(lisp, 1))));
}

void pk_fun_file_read_bytes(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_fs_file_read_bytes(lisp, pk_atom_assert_string(lisp, pk_stack_get(lisp, 1))));
}

void pk_fun_file_write(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *file_path = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    PKAtom *contents = pk_stack_get(lisp, 2);
    pk_fs_file_write(lisp, file_path, contents);
}

void pk_fun_file_append(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *file_path = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    PKAtom *contents = pk_stack_get(lisp, 2);
    pk_fs_file_append(lisp, file_path, contents);
}
    
void pk_fun_destroy(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtom *atom = pk_stack_get(lisp, 1);
    pk_stack_push(lisp, pk_atom_destroy(lisp, atom));
}

void pk_fun_array(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms slice = pk_stack_slice(lisp);
    pk_stack_push(lisp, (PKAtom *)pk_atom_array(lisp, slice));
}

void pk_fun_make_array(void *user_closure, Pocket lisp) {
    (void)user_closure;
    size_t count = pk_atom_number_to_size_t_or(lisp, pk_stack_get(lisp, 1), 0);
    PKAtom *fill = pk_stack_get(lisp, 2);
    pk_stack_push(lisp, (PKAtom *)pk_atom_array_make(lisp, count, fill));
}

void pk_fun_make_list(void *user_closure, Pocket lisp) {
    (void)user_closure;
    size_t count = pk_atom_number_to_size_t_or(lisp, pk_stack_get(lisp, 1), 0);
    PKAtom *fill = pk_stack_get(lisp, 2);
    pk_stack_push(lisp, pk_atom_list_make(lisp, count, fill));
}

void pk_fun_make_string(void *user_closure, Pocket lisp) {
    (void)user_closure;
    size_t count = pk_atom_number_to_size_t_or(lisp, pk_stack_get(lisp, 1), 0);
    PKAtomString *fill = pk_atom_assert_string_nil_is_empty(lisp, pk_stack_get(lisp, 2));
    pk_stack_push(lisp, (PKAtom *)pk_atom_string_make(lisp, count, fill));
}

void pk_fun_make_blob(void *user_closure, Pocket lisp) {
    (void)user_closure;
    size_t count = pk_atom_number_to_size_t_or(lisp, pk_stack_get(lisp, 1), 0);
    PKAtom *fill = pk_stack_get(lisp, 2);
    pk_stack_push(lisp, (PKAtom *)pk_atom_blob_make(lisp, count, fill));
}

void pk_fun_string_is_numeric(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *string = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_string_is_numeric(string));
}

void pk_fun_string_is_alphabetic(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *string = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_string_is_alphabetic(string));
}

void pk_fun_string_is_whitespace(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *string = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_string_is_whitespace(string));
}

void pk_fun_string_is_alphanumeric(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *string = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_string_is_alphanumeric(string));
}

void pk_fun_string_is_graphic(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *string = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_string_is_graphic(string));
}

void pk_fun_string_is_upcase(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *string = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_string_is_upcase(string));
}

void pk_fun_string_is_downcase(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *string = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    pk_push_bool(lisp, pk_atom_string_is_downcase(string));
}

void pk_fun_string_upcase(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *string = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_string_upcase(lisp, string));
}

void pk_fun_string_downcase(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomString *string = pk_atom_assert_string(lisp, pk_stack_get(lisp, 1));
    pk_stack_push(lisp, (PKAtom *)pk_atom_string_downcase(lisp, string));
}

void pk_fun_seq_map(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtom *seq = pk_stack_get(lisp, 1);
    PKAtom *function = pk_stack_get(lisp, 2);
    pk_stack_push(lisp, pk_generic_seq_map(lisp, seq, function));
}

void pk_fun_seq_filter(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtom *seq = pk_stack_get(lisp, 1);
    PKAtom *function = pk_stack_get(lisp, 2);
    pk_stack_push(lisp, pk_generic_seq_filter(lisp, seq, function));
}

void pk_fun_seq_reduce(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtom *seq = pk_stack_get(lisp, 1);
    PKAtom *function = pk_stack_get(lisp, 2);
    PKAtom *init = pk_stack_get(lisp, 3);
    pk_stack_push(lisp, pk_generic_seq_reduce(lisp, seq, function, init));
}

void pk_fun_flatten(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, pk_atom_list_flatten_atom(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_append(void *user_closure, Pocket lisp) {
    (void)user_closure;
    int top = pk_top(lisp);
    for (int i = 2; i <= top; ++i) {
        pk_append(lisp, 1, i);
    }
}

void pk_fun_cat(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtoms atoms = pk_stack_slice(lisp);
    pk_stack_push(lisp, pk_generic_cat(lisp, atoms.e[0], atoms));
}

void pk_fun_split(void *user_closure, Pocket lisp) {
    (void)user_closure;
    bool trim = pk_atom_is_true(pk_stack_get(lisp, 3));
    pk_stack_push(lisp, pk_generic_split(lisp, pk_stack_get(lisp, 1), pk_stack_get(lisp, 2), trim));
}
    
void pk_fun_gensym(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_gensym(lisp);
}

void pk_fun_typeof(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_atom_symbol(lisp, pk_ident_type(pk_typeof(lisp, 1))));
}

void pk_fun_is_nil(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_nil(pk_stack_get(lisp, 1)));
}

void pk_fun_is_cons(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_cons(pk_stack_get(lisp, 1)));
}

void pk_fun_is_number(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_number(pk_stack_get(lisp, 1)));
}

void pk_fun_is_integer(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_int(pk_stack_get(lisp, 1)));
}

void pk_fun_is_float(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_float(pk_stack_get(lisp, 1)));
}

void pk_fun_is_string(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_string(pk_stack_get(lisp, 1)));
}

void pk_fun_is_character(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_character(pk_stack_get(lisp, 1)));
}

void pk_fun_is_byte(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_byte(pk_stack_get(lisp, 1)));
}

void pk_fun_is_symbol(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_symbol(pk_stack_get(lisp, 1)));
}

void pk_fun_is_keyword(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_keyword(pk_stack_get(lisp, 1)));
}

void pk_fun_is_blob(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_blob(pk_stack_get(lisp, 1)));
}

void pk_fun_is_cfun(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_cfun(pk_stack_get(lisp, 1)));
}

void pk_fun_is_lfun(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_lfun(pk_stack_get(lisp, 1)));
}

void pk_fun_is_function(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_function(pk_stack_get(lisp, 1)));
}

void pk_fun_is_array(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_array(pk_stack_get(lisp, 1)));
}

void pk_fun_is_object(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_object(pk_stack_get(lisp, 1)));
}

void pk_fun_is_macro(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_atom_is_macro(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_map(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_map(lisp, 1, 2);
}

void pk_fun_filter(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_filter(lisp, 1, 2);
}

void pk_fun_fap(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_fap(lisp, 1, 2);
}

void pk_fun_reduce(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_reduce(lisp, 1, 2, 3);
}

void pk_fun_alist_to_plist(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, pk_atom_alist_to_plist(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_plist_to_alist(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, pk_atom_plist_to_alist(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_el(void *user_closure, Pocket lisp) {
    (void)user_closure;
    size_t index = pk_atom_number_to_size_t(lisp, pk_atom_assert_number(lisp, pk_stack_get(lisp, 2)));
    pk_el(lisp, 1, index);
}

void pk_fun_el_or(void *user_closure, Pocket lisp) {
    (void)user_closure;
    size_t index = pk_atom_number_to_size_t(lisp, pk_atom_assert_number(lisp, pk_stack_get(lisp, 2)));
    pk_el_or(lisp, 1, index, 3);
}

void pk_fun_slice(void *user_closure, Pocket lisp) {
    (void)user_closure;
    size_t from = pk_atom_number_to_size_t(lisp, pk_atom_assert_number(lisp, pk_stack_get(lisp, 2)));
    size_t to = pk_atom_number_to_size_t(lisp, pk_atom_assert_number(lisp, pk_stack_get(lisp, 3)));
    pk_slice(lisp, 1, to, from);
}

void pk_fun_is_element(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_is_element(lisp, 1, 2);
}

void pk_fun_length(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_atom_size_t_assert(lisp, pk_length(lisp, 1)));
}

void pk_fun_to_list(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_to_list(lisp, 1);
}

void pk_fun_to_string(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_generic_to_string(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_to_bytes(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_generic_to_bytes(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_to_bytes_raw(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_generic_to_bytes_raw(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_to_symbol(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_generic_to_symbol(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_to_keyword(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_generic_to_keyword(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_to_int(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_generic_to_int(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_to_float(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, (PKAtom *)pk_generic_to_float(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_object(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtomSymbol *type = pk_atom_assert_symbol(lisp, pk_stack_get(lisp, 1));
    PKAtoms slice = pk_atoms_slice(pk_stack_slice(lisp), 1);
    pk_stack_push(lisp, (PKAtom *)pk_atom_object_cons(lisp, type, NULL, NULL, slice));
}

void pk_fun_make_object(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_object_ref(lisp, NULL, NULL, 1, 2);
}

void pk_fun_object_type(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_object_type(lisp, 1);
}

void pk_fun_put(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_put(lisp, 1, 2, 3);
}

void pk_fun_get(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_get(lisp, 1, 2);
}

void pk_fun_get_or(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_get_or(lisp, 1, 2, 3);
}

void pk_fun_remove(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_remove(lisp, 1, 2);
}

void pk_fun_is_property(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_push_bool(lisp, pk_is_property(lisp, 1, 2));
}

void pk_fun_properties(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_properties(lisp, 1);
}

void pk_fun_set_props(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_set_props(lisp, 1, 2);
}

void pk_fun_put_plist(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, pk_generic_property_put_plist(lisp, pk_stack_get(lisp, 1), pk_stack_get(lisp, 2)));
}

void pk_fun_put_alist(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, pk_generic_property_put_alist(lisp, pk_stack_get(lisp, 1), pk_stack_get(lisp, 2)));
}

void pk_fun_properties_to_alist(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, pk_generic_properties_to_alist(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_clear_properties(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_stack_push(lisp, pk_generic_property_clear(lisp, pk_stack_get(lisp, 1)));
}

void pk_fun_document(void *user_closure, Pocket lisp) {
    (void)user_closure;
    PKAtom *object = pk_stack_get(lisp, 1);
    PKAtom *doc = pk_stack_get(lisp, 2);
    pk_stack_push(lisp, pk_doc_put(lisp, object, doc));
}

void pk_fun_document_variable(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_document(lisp, PK_ENV_VAR, 1, 2);
}

void pk_fun_document_function(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_document(lisp, PK_ENV_FUN, 1, 2);
}

void pk_fun_variable_documentation(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_documentation(lisp, PK_ENV_VAR, 1);
}

void pk_fun_function_documentation(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_documentation(lisp, PK_ENV_FUN, 1);
}

void pk_fun_gc_collect(void *user_closure, Pocket lisp) {
    (void)user_closure;
    pk_gc_collect(lisp);
}

void pk_std_load_cfun(Pocket lisp) {
    PKFunLoad funs[] = {
        {.symbol = pk_str("identity"), .fun = pk_fun_identity, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("and"), .fun = pk_fun_and, .args = 0, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("or"), .fun = pk_fun_or, .args = 0, .arity = PK_ARITY_VARIADIC},
        
        {.symbol = pk_str("+"), .fun = pk_fun_add, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("-"), .fun = pk_fun_sub, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("*"), .fun = pk_fun_mul, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("/"), .fun = pk_fun_div, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("%"), .fun = pk_fun_mod, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("mod"), .fun = pk_fun_mod, .args = 2, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("sin"), .fun = pk_fun_sin, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("cos"), .fun = pk_fun_cos, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("tan"), .fun = pk_fun_tan, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("exp"), .fun = pk_fun_exp, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("log"), .fun = pk_fun_log, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("asin"), .fun = pk_fun_asin, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("acos"), .fun = pk_fun_acos, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("atan"), .fun = pk_fun_atan, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("sqrt"), .fun = pk_fun_sqrt, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("infinite?"), .fun = pk_fun_is_infinite, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("nan?"), .fun = pk_fun_is_nan, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("zero?"), .fun = pk_fun_is_zero, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("positive?"), .fun = pk_fun_is_positive, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("negative?"), .fun = pk_fun_is_negative, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("negetive?"), .fun = pk_fun_is_negative, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("odd?"), .fun = pk_fun_is_odd, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("even?"), .fun = pk_fun_is_even, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("max"), .fun = pk_fun_max, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("min"), .fun = pk_fun_min, .args = 2, .arity = PK_ARITY_VARIADIC},

        {.symbol = pk_str("floor/"), .fun = pk_fun_floor_div, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("floor-quotient"), .fun = pk_fun_floor_div, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("floor-remainder"), .fun = pk_fun_floor_remainder, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("truncate/"), .fun = pk_fun_truncate_div, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("truncate-quotient"), .fun = pk_fun_truncate_div, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("truncate-remainder"), .fun = pk_fun_truncate_remainder, .args = 2, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("floor"), .fun = pk_fun_floor, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("ceil"), .fun = pk_fun_ceil, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("truncate"), .fun = pk_fun_truncate, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("round"), .fun = pk_fun_round, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("lerp"), .fun = pk_fun_lerp, .args = 3, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("clamp"), .fun = pk_fun_clamp, .args = 3, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("wrap"), .fun = pk_fun_wrap, .args = 3, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("<"), .fun = pk_fun_lt, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("<="), .fun = pk_fun_lte, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str(">"), .fun = pk_fun_gt, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str(">="), .fun = pk_fun_gte, .args = 2, .arity = PK_ARITY_VARIADIC},

        {.symbol = pk_str("="), .fun = pk_fun_eq, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("eq?"), .fun = pk_fun_eq, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("object-eq?"), .fun = pk_fun_object_eq, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("struct-eq?"), .fun = pk_fun_struct_eq, .args = 2, .arity = PK_ARITY_VARIADIC},

        {.symbol = pk_str("cons"), .fun = pk_fun_cons, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("list"), .fun = pk_fun_list, .args = 0, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("assoc"), .fun = pk_fun_assoc, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("car"), .fun = pk_fun_car, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 1},
        {.symbol = pk_str("cdr"), .fun = pk_fun_cdr, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 1},
        {.symbol = pk_str("car-strict"), .fun = pk_fun_car_strict, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("cdr-strict"), .fun = pk_fun_cdr_strict, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("set-car"), .fun = pk_fun_set_car, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("set-cdr"), .fun = pk_fun_set_cdr, .args = 2, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("clone"), .fun = pk_fun_clone, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("circular?"), .fun = pk_fun_is_circular, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("set"), .fun = pk_fun_set, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("fset"), .fun = pk_fun_fset, .args = 2, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("fetch"), .fun = pk_fun_fetch, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("fetch-or"), .fun = pk_fun_fetch_or, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 1},
        {.symbol = pk_str("ffetch"), .fun = pk_fun_ffetch, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("ffetch-or"), .fun = pk_fun_ffetch_or, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 1},
        
        {.symbol = pk_str("bound?"), .fun = pk_fun_bound, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("fbound?"), .fun = pk_fun_fbound, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("unbind"), .fun = pk_fun_unbind, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("funbind"), .fun = pk_fun_funbind, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("list-vars"), .fun = pk_fun_list_vars, .args = 0, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("list-funs"), .fun = pk_fun_list_funs, .args = 0, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("list-symbols"), .fun = pk_fun_list_symbols, .args = 0, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("funcatch"), .fun = pk_fun_funcatch, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("propagate"), .fun = pk_fun_propagate, .args = 0, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("throw"), .fun = pk_fun_throw, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("error"), .fun = pk_fun_error, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("hexdump"), .fun = pk_fun_hexdump, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("stacktrace"), .fun = pk_fun_stacktrace, .args = 1, .arity = PK_ARITY_OPTIONAL, .options = 1},

        {.symbol = pk_str("parse-expr"), .fun = pk_fun_parse_expr, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("parse-exprlist"), .fun = pk_fun_parse_exprlist, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("parse-data-expr"), .fun = pk_fun_parse_data_expr, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("parse-data-exprlist"), .fun = pk_fun_parse_data_exprlist, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("apply"), .fun = pk_fun_apply, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("macro-apply"), .fun = pk_fun_macro_apply, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("funcall"), .fun = pk_fun_funcall, .args = 1, .arity = PK_ARITY_VARIADIC},
        
        {.symbol = pk_str("eval"), .fun = pk_fun_eval, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("evlist"), .fun = pk_fun_evlist, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("format"), .fun = pk_fun_format, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("compile"), .fun = pk_fun_compile, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("macroexpand1"), .fun = pk_fun_macroexpand1, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("macroexpand"), .fun = pk_fun_macroexpand, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("print"), .fun = pk_fun_print, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("princ"), .fun = pk_fun_princ, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("pp"), .fun = pk_fun_pp, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("pp-str"), .fun = pk_fun_pp_str, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("puts"), .fun = pk_fun_puts, .args = 1, .arity = PK_ARITY_VARIADIC},
        
        {.symbol = pk_str("file-read-string"), .fun = pk_fun_file_read_string, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("file-read-bytes"), .fun = pk_fun_file_read_bytes, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("file-write"), .fun = pk_fun_file_write, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("file-append"), .fun = pk_fun_file_append, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("read-user-input"), .fun = pk_fun_read_user_input, .args = 0, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("array"), .fun = pk_fun_array, .args = 0, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("make-array"), .fun = pk_fun_make_array, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 2},
        {.symbol = pk_str("make-list"), .fun = pk_fun_make_list, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 2},
        {.symbol = pk_str("make-string"), .fun = pk_fun_make_string, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 2},
        {.symbol = pk_str("make-blob"), .fun = pk_fun_make_blob, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 2},
        {.symbol = pk_str("append"), .fun = pk_fun_append, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("cat"), .fun = pk_fun_cat, .args = 2, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("split"), .fun = pk_fun_split, .args = 3, .arity = PK_ARITY_OPTIONAL, .options = 1},
        {.symbol = pk_str("el"), .fun = pk_fun_el, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("el-or"), .fun = pk_fun_el_or, .args = 3, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("slice"), .fun = pk_fun_slice, .args = 3, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("element?"), .fun = pk_fun_is_element, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("length"), .fun = pk_fun_length, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("string-numeric?"), .fun = pk_fun_string_is_numeric, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("string-alphabetic?"), .fun = pk_fun_string_is_alphabetic, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("string-whitespace?"), .fun = pk_fun_string_is_whitespace, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("string-alphanumeric?"), .fun = pk_fun_string_is_alphanumeric, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("string-graphic?"), .fun = pk_fun_string_is_graphic, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("string-upcase?"), .fun = pk_fun_string_is_upcase, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("string-downcase?"), .fun = pk_fun_string_is_downcase, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("string-upcase"), .fun = pk_fun_string_upcase, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("string-downcase"), .fun = pk_fun_string_downcase, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("seq-map"), .fun = pk_fun_seq_map, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("seq-filter"), .fun = pk_fun_seq_filter, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("seq-reduce"), .fun = pk_fun_seq_reduce, .args = 3, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("flatten"), .fun = pk_fun_flatten, .args = 1, .arity = PK_ARITY_NORMAL},
        
        {.symbol = pk_str("gensym"), .fun = pk_fun_gensym, .args = 0, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("typeof"), .fun = pk_fun_typeof, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("nil?"), .fun = pk_fun_is_nil, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("cons?"), .fun = pk_fun_is_cons, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("number?"), .fun = pk_fun_is_number, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("integer?"), .fun = pk_fun_is_integer, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("float?"), .fun = pk_fun_is_float, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("string?"), .fun = pk_fun_is_string, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("char?"), .fun = pk_fun_is_character, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("byte?"), .fun = pk_fun_is_byte, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("symbol?"), .fun = pk_fun_is_symbol, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("keyword?"), .fun = pk_fun_is_keyword, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("blob?"), .fun = pk_fun_is_blob, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("c-function?"), .fun = pk_fun_is_cfun, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("lisp-function?"), .fun = pk_fun_is_lfun, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("function?"), .fun = pk_fun_is_function, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("array?"), .fun = pk_fun_is_array, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("object?"), .fun = pk_fun_is_object, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("macro?"), .fun = pk_fun_is_macro, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("destroy"), .fun = pk_fun_destroy, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("map"), .fun = pk_fun_map, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("filter"), .fun = pk_fun_filter, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("fap"), .fun = pk_fun_fap, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("reduce"), .fun = pk_fun_reduce, .args = 3, .arity = PK_ARITY_OPTIONAL, .options = 1},
        
        {.symbol = pk_str("alist->plist"), .fun = pk_fun_alist_to_plist, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("plist->alist"), .fun = pk_fun_plist_to_alist, .args = 1, .arity = PK_ARITY_NORMAL},
        
        {.symbol = pk_str("->list"), .fun = pk_fun_to_list, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("->string"), .fun = pk_fun_to_string, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("->bytes"), .fun = pk_fun_to_bytes, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("->bytes-raw"), .fun = pk_fun_to_bytes_raw, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("->symbol"), .fun = pk_fun_to_symbol, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("->keyword"), .fun = pk_fun_to_keyword, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("->int"), .fun = pk_fun_to_int, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("->float"), .fun = pk_fun_to_float, .args = 1, .arity = PK_ARITY_NORMAL},
        
        {.symbol = pk_str("object"), .fun = pk_fun_object, .args = 1, .arity = PK_ARITY_VARIADIC},
        {.symbol = pk_str("make-object"), .fun = pk_fun_make_object, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 1},
        {.symbol = pk_str("object-type"), .fun = pk_fun_object_type, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("put"), .fun = pk_fun_put, .args = 3, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("get"), .fun = pk_fun_get, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("get-or"), .fun = pk_fun_get_or, .args = 3, .arity = PK_ARITY_OPTIONAL, .options = 1},
        {.symbol = pk_str("remove"), .fun = pk_fun_remove, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("property?"), .fun = pk_fun_is_property, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("properties"), .fun = pk_fun_properties, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("set-props"), .fun = pk_fun_set_props, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("put-plist"), .fun = pk_fun_put_plist, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("put-alist"), .fun = pk_fun_put_alist, .args = 2, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("properties->alist"), .fun = pk_fun_properties_to_alist, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("clear-properties"), .fun = pk_fun_clear_properties, .args = 1, .arity = PK_ARITY_NORMAL},

        {.symbol = pk_str("document"), .fun = pk_fun_document, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 1},
        {.symbol = pk_str("document-variable"), .fun = pk_fun_document_variable, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 1},
        {.symbol = pk_str("document-function"), .fun = pk_fun_document_function, .args = 2, .arity = PK_ARITY_OPTIONAL, .options = 1},
        {.symbol = pk_str("variable-documentation"), .fun = pk_fun_variable_documentation, .args = 1, .arity = PK_ARITY_NORMAL},
        {.symbol = pk_str("function-documentation"), .fun = pk_fun_function_documentation, .args = 1, .arity = PK_ARITY_NORMAL},
        
        {.symbol = pk_str("gc-collect"), .fun = pk_fun_gc_collect, .args = 0, .arity = PK_ARITY_NORMAL},
        
    };

    size_t length = pk_alen(funs);

    for (size_t i = 0; i < length; ++i) {
        PKFunLoad fun = funs[i];
        PKFunArgs args = (PKFunArgs) {
            .args = fun.args,
            .arity = fun.arity,
            .options = fun.options,
        };
        pk_push_symbol(lisp, fun.symbol);
        pk_push_function(lisp, NULL, fun.fun, &args);
        pk_set(lisp, PK_ENV_FUN, -2, -1);
        pk_pop3(lisp);
    }
}

void pk_std_load_lfun(Pocket lisp) {
    pk_push_string(lisp, pk_str(PK_STD_CODE));
    pk_parse(lisp, -1, PK_MODE_EXPRLIST);
    pk_eval(lisp, -1, PK_MODE_EXPRLIST);
    pk_pop2(lisp);
}

void pk_std_load(Pocket lisp) {
    pk_std_load_cfun(lisp);
    pk_std_load_lfun(lisp);
}
