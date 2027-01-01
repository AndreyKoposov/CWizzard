#include <fcntl.h>
#include <unistd.h>

#include <CUnit/Basic.h>

#include "test_lexer.h"
#include "test_parser.h"
#include "test_interpreter.h"
#include "test_validator.h"
#include "test_resolver.h"

#include "printer.h"


CU_ErrorCode cleanup() {
    CU_cleanup_registry();
    return CU_get_error();
}

int main() {
    CU_pSuite lexerS = NULL;
    CU_pSuite parserS = NULL;
    CU_pSuite interpreterS = NULL;
    CU_pSuite validatorS = NULL;
    CU_pSuite resolverS = NULL;

    int parser_file = open("parser.txt", O_CREAT | O_TRUNC);
    close(parser_file);

    if (CUE_SUCCESS != CU_initialize_registry()) return CU_get_error();

    lexerS = CU_add_suite("Lexer", NULL, NULL);
    if (lexerS == NULL) cleanup();
    parserS = CU_add_suite("Parser", NULL, NULL);
    if (parserS == NULL) cleanup();
    interpreterS = CU_add_suite("Interpreter", NULL, NULL);
    if (interpreterS == NULL) cleanup();
    validatorS = CU_add_suite("Validator", NULL, NULL);
    if (validatorS == NULL) cleanup();
    resolverS = CU_add_suite("Resolver", NULL, NULL);
    if (resolverS == NULL) cleanup();

    printer_set_mode(M_QUIET);

    if (!CU_add_test(lexerS, "#1", test_1)) cleanup();
    if (!CU_add_test(lexerS, "#2", test_2)) cleanup();
    if (!CU_add_test(lexerS, "#3", test_3)) cleanup();
    if (!CU_add_test(lexerS, "#4", test_4)) cleanup();
    if (!CU_add_test(lexerS, "#5", test_5)) cleanup();
    if (!CU_add_test(lexerS, "#6", test_6)) cleanup();
    if (!CU_add_test(lexerS, "#7", test_7)) cleanup();
    if (!CU_add_test(lexerS, "#8", test_8)) cleanup();
    if (!CU_add_test(lexerS, "#9", test_9)) cleanup();
    if (!CU_add_test(lexerS, "#10", test_10)) cleanup();
    if (!CU_add_test(lexerS, "#11", test_11)) cleanup();
    if (!CU_add_test(lexerS, "#12", test_12)) cleanup();
    if (!CU_add_test(lexerS, "#13", test_13)) cleanup();
    if (!CU_add_test(lexerS, "#14", test_14)) cleanup();
    if (!CU_add_test(lexerS, "#15", test_15)) cleanup();
    if (!CU_add_test(lexerS, "#16", test_16)) cleanup();
    if (!CU_add_test(lexerS, "#17", test_17)) cleanup();
    if (!CU_add_test(lexerS, "#18", test_18)) cleanup();
    if (!CU_add_test(lexerS, "#19", test_19)) cleanup();
    if (!CU_add_test(lexerS, "#20", test_20)) cleanup();
    if (!CU_add_test(lexerS, "#21", test_21)) cleanup();
    if (!CU_add_test(lexerS, "#22", test_22)) cleanup();
    if (!CU_add_test(lexerS, "#23", test_23)) cleanup();
    if (!CU_add_test(lexerS, "#24", test_24)) cleanup();
    if (!CU_add_test(lexerS, "#25", test_25)) cleanup();
    if (!CU_add_test(lexerS, "#26", test_26)) cleanup();
    if (!CU_add_test(lexerS, "#27", test_27)) cleanup();
    if (!CU_add_test(lexerS, "#28", test_28)) cleanup();

    if (!CU_add_test(parserS, "#1", test_parser_1)) cleanup();
    if (!CU_add_test(parserS, "#2", test_parser_2)) cleanup();
    if (!CU_add_test(parserS, "#3", test_parser_3)) cleanup();
    if (!CU_add_test(parserS, "#4", test_parser_4)) cleanup();
    if (!CU_add_test(parserS, "#5", test_parser_5)) cleanup();
    if (!CU_add_test(parserS, "#6", test_parser_6)) cleanup();
    if (!CU_add_test(parserS, "#7", test_parser_7)) cleanup();
    if (!CU_add_test(parserS, "#8", test_parser_8)) cleanup();
    if (!CU_add_test(parserS, "#9", test_parser_9)) cleanup();
    if (!CU_add_test(parserS, "#10", test_parser_10)) cleanup();
    if (!CU_add_test(parserS, "#11", test_parser_11)) cleanup();
    if (!CU_add_test(parserS, "#12", test_parser_12)) cleanup();
    if (!CU_add_test(parserS, "#13", test_parser_13)) cleanup();
    if (!CU_add_test(parserS, "#14", test_parser_14)) cleanup();
    if (!CU_add_test(parserS, "#15", test_parser_15)) cleanup();
    if (!CU_add_test(parserS, "#16", test_parser_16)) cleanup();
    if (!CU_add_test(parserS, "#17", test_parser_17)) cleanup();
    if (!CU_add_test(parserS, "#18", test_parser_18)) cleanup();
    if (!CU_add_test(parserS, "#19", test_parser_19)) cleanup();
    if (!CU_add_test(parserS, "#20", test_parser_20)) cleanup();
    if (!CU_add_test(parserS, "#21", test_parser_21)) cleanup();
    if (!CU_add_test(parserS, "#22", test_parser_22)) cleanup();
    if (!CU_add_test(parserS, "#23", test_parser_23)) cleanup();
    if (!CU_add_test(parserS, "#24", test_parser_24)) cleanup();
    if (!CU_add_test(parserS, "#25", test_parser_25)) cleanup();
    if (!CU_add_test(parserS, "#26", test_parser_26)) cleanup();
    if (!CU_add_test(parserS, "#27", test_parser_27)) cleanup();
    if (!CU_add_test(parserS, "#28", test_parser_28)) cleanup();
    if (!CU_add_test(parserS, "#29", test_parser_29)) cleanup();

    if (!CU_add_test(interpreterS, "#1", test_interpreter_1)) cleanup();
    if (!CU_add_test(interpreterS, "#2", test_interpreter_2)) cleanup();
    if (!CU_add_test(interpreterS, "#3", test_interpreter_3)) cleanup();
    if (!CU_add_test(interpreterS, "#4", test_interpreter_4)) cleanup();
    if (!CU_add_test(interpreterS, "#5", test_interpreter_5)) cleanup();
    if (!CU_add_test(interpreterS, "#6", test_interpreter_6)) cleanup();
    if (!CU_add_test(interpreterS, "#7", test_interpreter_7)) cleanup();
    if (!CU_add_test(interpreterS, "#8", test_interpreter_8)) cleanup();
    if (!CU_add_test(interpreterS, "#9", test_interpreter_arith_1)) cleanup();
    if (!CU_add_test(interpreterS, "#10", test_interpreter_strings_1)) cleanup();
    if (!CU_add_test(interpreterS, "#11", test_interpreter_lists_1)) cleanup();
    if (!CU_add_test(interpreterS, "#12", test_interpreter_exe_1)) cleanup();
    if (!CU_add_test(interpreterS, "#13", test_interpreter_fields_1)) cleanup();
    if (!CU_add_test(interpreterS, "#14", test_interpreter_increment_1)) cleanup();
    if (!CU_add_test(interpreterS, "#15", test_interpreter_increment_2)) cleanup();
    if (!CU_add_test(interpreterS, "#16", test_interpreter_if_nested_1)) cleanup();
    if (!CU_add_test(interpreterS, "#17", test_interpreter_if_no_else_1)) cleanup();
    if (!CU_add_test(interpreterS, "#18", test_interpreter_for_number_1)) cleanup();
    if (!CU_add_test(interpreterS, "#19", test_interpreter_for_list_1)) cleanup();
    if (!CU_add_test(interpreterS, "#20", test_interpreter_if_in_for_1)) cleanup();
    if (!CU_add_test(interpreterS, "#21", test_interpreter_exe_args_1)) cleanup();
    if (!CU_add_test(interpreterS, "#22", test_interpreter_deps_1)) cleanup();
    if (!CU_add_test(interpreterS, "#23", test_interpreter_pass_1)) cleanup();
    if (!CU_add_test(interpreterS, "#24", test_interpreter_empty_program_1)) cleanup();
    if (!CU_add_test(interpreterS, "#25", test_interpreter_conditions_1)) cleanup();
    if (!CU_add_test(interpreterS, "#26", test_interpreter_field_increment_1)) cleanup();
    if (!CU_add_test(interpreterS, "#27", test_interpreter_parens_1)) cleanup();
    if (!CU_add_test(interpreterS, "#28", test_interpreter_neg_exe_no_name_1)) cleanup();
    if (!CU_add_test(interpreterS, "#29", test_interpreter_neg_exe_increment_arg_1)) cleanup();
    if (!CU_add_test(interpreterS, "#30", test_interpreter_neg_exe_positional_1)) cleanup();
    if (!CU_add_test(interpreterS, "#31", test_interpreter_neg_undefined_var_1)) cleanup();
    if (!CU_add_test(interpreterS, "#32", test_interpreter_neg_field_on_scalar_1)) cleanup();
    if (!CU_add_test(interpreterS, "#33", test_interpreter_neg_field_assign_scalar_1)) cleanup();
    if (!CU_add_test(interpreterS, "#34", test_interpreter_neg_syntax_if_empty_body_1)) cleanup();
    if (!CU_add_test(interpreterS, "#35", test_interpreter_neg_syntax_for_no_in_1)) cleanup();
    if (!CU_add_test(interpreterS, "#36", test_interpreter_neg_syntax_orphan_else_1)) cleanup();
    if (!CU_add_test(interpreterS, "#37", test_interpreter_neg_syntax_unclosed_list_1)) cleanup();
    if (!CU_add_test(interpreterS, "#38", test_interpreter_neg_syntax_trailing_comma_list_1)) cleanup();
    if (!CU_add_test(interpreterS, "#39", test_interpreter_neg_syntax_trailing_comma_args_1)) cleanup();
    if (!CU_add_test(interpreterS, "#40", test_interpreter_neg_syntax_empty_list_elem_1)) cleanup();
    if (!CU_add_test(interpreterS, "#41", test_interpreter_comments_and_increment)) cleanup();
    if (!CU_add_test(interpreterS, "#42", test_interpreter_eoi_error)) cleanup();

    if (!CU_add_test(validatorS, "#1", test_validator_cycle)) cleanup();
    if (!CU_add_test(validatorS, "#2", test_validator_no_cycle)) cleanup();
    if (!CU_add_test(validatorS, "#3", test_validator_long_cycle)) cleanup();
    if (!CU_add_test(validatorS, "#4", test_validator_duplicates)) cleanup();

    if (!CU_add_test(resolverS, "#1", test_resolver_sources)) cleanup();

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    cleanup();
}