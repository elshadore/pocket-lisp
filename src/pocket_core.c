#include "pocket_internals.h"

void pk_init_cache(Pocket lisp) {
    PKCache *c = &lisp->cache;
    
    c->kw_opt = pk_atom_keyword(lisp, pk_str("opt"));
    c->kw_optional = pk_atom_keyword(lisp, pk_str("optional"));
    c->kw_rest = pk_atom_keyword(lisp, pk_str("rest"));
    c->kw_key = pk_atom_keyword(lisp, pk_str("key"));
    c->kw_doc = pk_atom_keyword(lisp, pk_str("doc"));
    c->kw_macro = pk_atom_keyword(lisp, pk_str("macro"));
    
    c->special_form_marker = pk_atom_symbol(lisp, pk_str("Special-Form-Marker"));

    c->lambda = pk_atom_symbol_special_form(lisp, pk_str("lambda"), pk_str("TODO: special form documentation"));
    c->macro = pk_atom_symbol_special_form(lisp, pk_str("macro"), pk_str("TODO: special form documentation"));
    c->defvar = pk_atom_symbol_special_form(lisp, pk_str("defvar"), pk_str("TODO: special form documentation"));
    c->defun = pk_atom_symbol_special_form(lisp, pk_str("defun"), pk_str("TODO: special form documentation"));
    c->defmacro = pk_atom_symbol_special_form(lisp, pk_str("defmacro"), pk_str("TODO: special form documentation"));
    c->progn = pk_atom_symbol_special_form(lisp, pk_str("progn"), pk_str("TODO: special form documentation"));
    c->sym_if = pk_atom_symbol_special_form(lisp, pk_str("if"), pk_str("TODO: special form documentation"));
    c->sym_while = pk_atom_symbol_special_form(lisp, pk_str("while"), pk_str("TODO: special form documentation"));
    c->var = pk_atom_symbol_special_form(lisp, pk_str("var"), pk_str("TODO: special form documentation"));
    c->fvar = pk_atom_symbol_special_form(lisp, pk_str("fvar"), pk_str("TODO: special form documentation"));
    c->setq = pk_atom_symbol_special_form(lisp, pk_str("setq"), pk_str("TODO: special form documentation"));
    c->fsetq = pk_atom_symbol_special_form(lisp, pk_str("fsetq"), pk_str("TODO: special form documentation"));
    c->let = pk_atom_symbol_special_form(lisp, pk_str("let"), pk_str("TODO: special form documentation"));
    c->let_star = pk_atom_symbol_special_form(lisp, pk_str("let*"), pk_str("TODO: special form documentation"));
    c->let_environment = pk_atom_symbol_special_form(lisp, pk_str("let-environment"), pk_str("TODO: special form documentation"));
    c->protect = pk_atom_symbol_special_form(lisp, pk_str("protect"), pk_str("TODO: special form documentation"));
    c->unwind_protect = pk_atom_symbol_special_form(lisp, pk_str("unwind-protect"), pk_str("TODO: special form documentation"));
    c->flet = pk_atom_symbol_special_form(lisp, pk_str("flet"), pk_str("TODO: special form documentation"));
    c->flet_star = pk_atom_symbol_special_form(lisp, pk_str("flet*"), pk_str("TODO: special form documentation"));
    c->apply = pk_atom_symbol_special_form(lisp, pk_str("apply"), pk_str("TODO: special form documentation"));
    c->macro_apply = pk_atom_symbol_special_form(lisp, pk_str("macro-apply"), pk_str("TODO: special form documentation"));
    c->quote = pk_atom_symbol_special_form(lisp, pk_str("quote"), pk_str("TODO: special form documentation"));
    c->quasiquote = pk_atom_symbol_special_form(lisp, pk_str("quasiquote"), pk_str("TODO: special form documentation"));
    c->unquote = pk_atom_symbol_special_form(lisp, pk_str("unquote"), pk_str("TODO: special form documentation"));
    c->unquote_splice = pk_atom_symbol_special_form(lisp, pk_str("unquote-splice"), pk_str("TODO: special form documentation"));
    c->string_substitute = pk_atom_symbol_special_form(lisp, pk_str("string-substitute"), pk_str("TODO: special form documentation"));
    
    c->sym_and = pk_atom_symbol(lisp, pk_str("and"));
    c->sym_or = pk_atom_symbol(lisp, pk_str("or"));
    
    c->block = pk_atom_symbol(lisp, pk_str("block"));
    c->error = pk_atom_symbol(lisp, pk_str("error"));
    c->error_trace = pk_atom_symbol(lisp, pk_str("*error-trace*"));
    c->throw = pk_atom_symbol(lisp, pk_str("throw"));
    c->throw_type = pk_atom_symbol(lisp, pk_str("throw-type"));
    c->throw_value = pk_atom_symbol(lisp, pk_str("throw-value"));
    c->user = pk_atom_symbol(lisp, pk_str("user"));
    c->fastcall = pk_atom_symbol(lisp, pk_str("fastcall"));
    c->decimal = pk_atom_symbol(lisp, pk_str("decimal"));
    c->octal = pk_atom_symbol(lisp, pk_str("octal"));
    c->hexadecimal = pk_atom_symbol(lisp, pk_str("hexadecimal"));
    c->binary = pk_atom_symbol(lisp, pk_str("binary"));
    c->number_print_style = pk_atom_symbol(lisp, pk_str("*number-print-style*"));
    c->pretty_printing = pk_atom_symbol(lisp, pk_str("*pretty-printing*"));
    c->gc_mode = pk_atom_symbol(lisp, pk_str("*gc-mode*"));
    c->sym_auto = pk_atom_symbol(lisp, pk_str("auto"));
    c->manual = pk_atom_symbol(lisp, pk_str("manual"));
    
    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.error_trace, &PK_ATOM_TRUE);
    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.pretty_printing, &PK_ATOM_TRUE);
    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.number_print_style, (PKAtom *)c->decimal);
    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.gc_mode, (PKAtom *)c->sym_auto);
}

Pocket pk_init(void *user_env, PKAllocFun alloc) {
    // NOTE: we have to do this because uhhh idk something about setjmp/longjmp clobbering register variables.
    struct PocketLispMachine_ *volatile lisp = (struct PocketLispMachine_ *)(alloc)(user_env, NULL, 0, sizeof(PocketLispMachine));
    if (lisp == NULL) {
        return NULL;
    }

    *lisp = POCKET_LISP_MACHINE_EMPTY;
    lisp->user_env = user_env;
    lisp->alloc = alloc;

    pk_init_cache(lisp);

    PKJmp jmp;
    pk_jmp_enter(lisp, &jmp);

    if (setjmp(jmp.buf) != 0) {
        pk_jmp_leave(lisp);
        pk_deinit(lisp);
        return NULL;
    }

    pk_std_load(lisp);

    pk_jmp_leave(lisp);

    // NOTE: When creating the LISP we have gc disabled, we then enable it after init and do a gc collect.
    lisp->gc.enabled = true;
    pk_gc_collect_internal(lisp, PK_GC_AUTO);

    return lisp;
}

void pk_deinit(Pocket lisp) {
    if (lisp == NULL) {
        return;
    }

    pk_throw_clear(lisp);
    pk_writer_destroy(lisp);
    pk_array_deinit(lisp, &lisp->stack);
    pk_free(lisp, lisp->frames.e, lisp->frames.capacity * sizeof(PKFrame));
    lisp->frames = PK_FRAMES_EMPTY;
    pk_free(lisp, lisp->lets.e, lisp->lets.capacity * sizeof(PKLet));
    lisp->lets = PK_LETS_EMPTY;
    pk_hashmap_deinit(lisp, &lisp->symbolizer);
    pk_hashmap_deinit(lisp, &lisp->keywordizer);
    
    pk_gc_collect_internal(lisp, PK_GC_AUTO);

    #ifdef PK_CFLAG_DEBUG
    pk_debug_deinit(lisp);
    #endif

    {
        PKPool *iter = lisp->pool;
        while (iter != NULL) {
            PKPool *pool = iter;
            iter = iter->next;
            pk_free(lisp, pool, sizeof(PKPool));
        }
    }

    {
        PKAllocFun alloc = lisp->alloc;
        void *user_env = lisp->user_env;
        *lisp = POCKET_LISP_MACHINE_EMPTY;
        (alloc)(user_env, lisp, sizeof(PocketLispMachine), 0);
    }
}

void *pk_user_env(Pocket lisp) {
    return lisp->user_env;
}
