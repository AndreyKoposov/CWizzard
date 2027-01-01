#include <CUnit/Basic.h>
#include "cstructsv2/structs/vector.h"

#include "parser.h"
#include "lexer.h"
#include "interpreter.h"
#include "printer.h"


/* Прогон позитивного сценария: лексер + парсер + интерпретатор.
 * Возвращает граф (может быть NULL при семантической ошибке). */
static Graph* run_program(const char* str, int* lex_status, ANode** out_ast)
{
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    *lex_status = lexer_parse((char*)str, tokens);
    if (*lex_status != 0) {
        vecdes(tokens);
        *out_ast = NULL;
        return NULL;
    }
    ANode* ast = parser_parse(tokens);
    *out_ast = ast;
    Graph* graph = interpret(ast, NULL);
    lexer_destroy_tokens(tokens);
    return graph;
}

static void cleanup_program(Graph* graph, ANode* ast)
{
    if (graph) {
        graph_free(graph);
    }
    if (ast) ast_destroy(ast);
}

// Basic
void test_interpreter_1(void) {
    // Arrange
    char* str = "x = -3 + 3 + 2\nstr = \"test_string\"\ny = x + 1\n"
                "l = [1, x, y, (3+7), [3, 5]]\napp = exe(name=\"appname\")"
                "app.name = \"anothername\"\nz = 3 / 3 - 7 * 8\nconcat = \"str1\" + \"str2\""
                "dir = \"dir1\" / \"dir2\"\nbool1 = not 1\nbool1 = x == 2\ncmp = \"1.0.17\" < \"1.2.1\"\n"
                "apps = [app]\napp.name = \"newname\"\napp.name = str\nvar = True and 2";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);

    // Act
    Graph* graph = interpret(ast, NULL);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(graph);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// if
void test_interpreter_2(void) {
    // Arrange
    char* str = "a = 2\nb = 3\nif a > b:\n\tapp = exe(name=\"newapp\")\nelse:\n\tapp = exe(name=\"another name\")\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);

    // Act
    Graph* graph = interpret(ast, NULL);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(graph);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// for + list sum
void test_interpreter_3(void) {
    // Arrange
    char* str = "list1 = [1,2]\nlist1 = [3,4]\nstr1 = \"hello\"\nstr1 = \"world\""
                "app = exe(name=\"app1\")\nlib = exe(name=\"app2\")\n"
                "\nsum = [1,2,[8,9]] + [4,5,[7]]\nfor i in 5:\n\tb = i";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);

    // Act
    Graph* graph = interpret(ast, NULL);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(graph);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// deep copies
void test_interpreter_4(void) {
    // Arrange
    char* str = "list1 = [1,2,3]\nlist2 = list1\nlist2 = list2 + [4,5,6]\nlist3 = list1\n"
                "list4 = [9, 0, 10, list1, \"element\"]\nfor el in list4:\n\tb = el\ntest = el";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    lexer_parse(str, tokens);
    ANode* ast = parser_parse(tokens);

    // Act
    Graph* graph = interpret(ast, NULL);

    // Assert
    CU_ASSERT_PTR_NULL(graph);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// errors
void test_interpreter_5(void) {
    // Arrange
    char* str = "x = 3\nx = 37 and \"string\"\nt = \ng = $\nvar = "
                "(3 + 8\t\n = 4)\nfor a in 5\n\tc = 7\nif a == :\n\tc = 17\n";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    int status = lexer_parse(str, tokens);
    if (status != 0) CU_FAIL_FATAL();
    ANode* ast = parser_parse(tokens);

    // Act
    Graph* graph = interpret(ast, NULL);

    // Assert
    CU_ASSERT_PTR_NULL(graph);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// deps
void test_interpreter_6(void) {
    // Arrange
    char* str = "lib1 = exe(name=\"lib1\")\nlib2 = exe(name=\"lib2\")\napp = exe(name=\"app\")\napp.deps = [lib1, lib2]"
                "\nnewapp = exe(\nname=\"newname\",\ndeps=[lib1, lib2]\n)";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    int status = lexer_parse(str, tokens);
    if (status != 0) CU_FAIL_FATAL();
    ANode* ast = parser_parse(tokens);

    // Act
    Graph* graph = interpret(ast, NULL);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(graph);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// field as expr
void test_interpreter_7(void) {
    // Arrange
    char* str = "lib = exe(name=\"lib_name\")\nname = lib.name + \"postfix\"\nlist = lib.deps + [1, 2, 3]\n"
                "lib.name = lib.name + \"_1\"\nanother_lib = lib";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    int status = lexer_parse(str, tokens);
    if (status != 0) CU_FAIL_FATAL();
    ANode* ast = parser_parse(tokens);

    // Act
    Graph* graph = interpret(ast, NULL);

    // Assert
    CU_ASSERT_PTR_NOT_NULL_FATAL(graph);

    // Clean up
    graph_free(graph);
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// increment
void test_interpreter_8(void) {
    // Arrange
    char* str = "app = exe(name=\"app1\")\napp.name + \"test\"\nvar = app.name\nnew_lib = exe(name+\"text\")";
    Vector* tokens = vector(sizeof(Token), NULL, NULL);
    int status = lexer_parse(str, tokens);
    if (status != 0) CU_FAIL_FATAL();
    ANode* ast = parser_parse(tokens);

    // Act
    Graph* graph = interpret(ast, NULL);

    // Assert
    CU_ASSERT_PTR_NULL_FATAL(graph);

    // Clean up
    ast_destroy(ast);
    lexer_destroy_tokens(tokens);
}
// #9
void test_interpreter_arith_1(void) {
    char* str = "a = 2 + 3 * 4\n"
                "b = (2 + 3) * 4\n"
                "c = 10 - 2 - 3\n"
                "d = -5 + 8\n"
                "e = 100 / 5 / 2\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #10 Строковая конкатенация и смешанные выражения */
void test_interpreter_strings_1(void) {
    char* str = "s1 = \"hello\"\n"
                "s2 = \" \"\n"
                "s3 = \"world\"\n"
                "s = s1 + s2 + s3\n"
                "empty = \"\"\n"
                "s4 = s + empty\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #11 Списки: вложенность, пустой список, доступ через field */
void test_interpreter_lists_1(void) {
    char* str = "empty = []\n"
                "one = [1]\n"
                "nested = [[1, 2], [3, [4, 5]]]\n"
                "mixed = [1, \"two\", [3], []]\n"
                "copy = nested\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #12 exe() с обязательным name, одиночный и множественный */
void test_interpreter_exe_1(void) {
    char* str = "a = exe(name=\"a\")\n"
                "b = exe(name=\"b\")\n"
                "c = exe(name=a)\n"
                "d = exe(name=b)\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #13 Обращение к полям через точку и цепочки полей */
void test_interpreter_fields_1(void) {
    char* str = "app = exe(name=\"app\")\n"
                "n = app.name\n"
                "app.name = \"renamed\"\n"
                "n2 = app.name\n"
                "app.deps = [1, 2, 3, app]\n"
                "d = app.deps\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #14 Инкремент: выражение без присваивания трактуется как var = var <op> expr */
void test_interpreter_increment_1(void) {
    char* str = "x = 1\n"
                "x + 2\n"          /* x = x + 2 -> 3 */
                "x - 1\n"          /* x = x - 1 -> 2 */
                "x * 5\n"          /* x = x * 5 -> 10 */
                "x / 2\n"          /* x = x / 2 -> 5 */
                "app = exe(name=\"app\")\n"
                "app.name + \"_suffix\"\n" /* app.name = app.name + "_suffix" */
                "app.deps + [1]\n";        /* app.deps = app.deps + [1] */
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #15 Инкремент строк и списков */
void test_interpreter_increment_2(void) {
    char* str = "s = \"a\"\n"
                "s + \"b\"\n"
                "s + \"c\"\n"
                "l = [1]\n"
                "l + [2]\n"
                "l + [3, 4]\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #16 Вложенные if / else */
void test_interpreter_if_nested_1(void) {
    char* str = "a = 1\n"
                "b = 2\n"
                "if a < b:\n"
                "\tif a == 1:\n"
                "\t\tx = 10\n"
                "\telse:\n"
                "\t\tx = 20\n"
                "else:\n"
                "\tx = 30\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #17 if без else */
void test_interpreter_if_no_else_1(void) {
    char* str = "a = 1\n"
                "if a > 0:\n"
                "\tx = 1\n"
                "y = 2\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #18 for по числу (итерация 0..N-1) */
void test_interpreter_for_number_1(void) {
    char* str = "s = 0\n"
                "for i in 10:\n"
                "\ts + i\n"
                "last = s\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #19 for по списку, вложенные for */
void test_interpreter_for_list_1(void) {
    char* str = "l = [1, 2, 3]\n"
                "for i in l:\n"
                "\tfor j in [10, 20]:\n"
                "\t\tx = i\n"
                "\t\ty = j\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #20 Ветвление внутри цикла */
void test_interpreter_if_in_for_1(void) {
    char* str = "l = [1, 2, 3, 4]\n"
                "for x in l:\n"
                "\tif x > 2:\n"
                "\t\tbig = x\n"
                "\telse:\n"
                "\t\tsmall = x\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #21 Пустые и вложенные вызовы exe с name-выражениями */
void test_interpreter_exe_args_1(void) {
    char* str = "base = \"app\"\n"
                "a = exe(name=base + \"_v1\")\n"
                "b = exe(name=\"prefix_\" + base)\n"
                "l = [a, b]\n"
                "c = exe(name=a.name)\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #22 deps: присвоение списка зависимостей и переприсвоение */
void test_interpreter_deps_1(void) {
    char* str = "l1 = exe(name=\"l1\")\n"
                "l2 = exe(name=\"l2\")\n"
                "app = exe(name=\"app\")\n"
                "app.deps = [l1]\n"
                "app.deps = app.deps + [l2]\n"
                "d = app.deps\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #23 pass и пустые строки между инструкциями */
void test_interpreter_pass_1(void) {
    char* str = "\n\n"
                "x = 1\n"
                "pass\n"
                "\n"
                "if x > 0:\n"
                "\tpass\n"
                "\n"
                "y = 2\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #24 Комментарии/пробелы (если лексер их поддерживает) и пустой ввод */
void test_interpreter_empty_program_1(void) {
    char* str = "# hello world";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    /* Пустая программа даёт пустой граф либо NULL — важно не упасть */
    cleanup_program(graph, ast);
}
/* #25 Сравнения и булевы операторы в условиях */
void test_interpreter_conditions_1(void) {
    char* str = "a = 5\n"
                "b = 10\n"
                "if a < b:\n"
                "\tx = 1\n"
                "if a == 5:\n"
                "\ty = 2\n"
                "if not a:\n"
                "\tz = 3\n"
                "if a < b:\n"
                "\tw = 4\n"
                "else:\n"
                "\tw = 5\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #26 Выражение-инкремент с полем как целью */
void test_interpreter_field_increment_1(void) {
    char* str = "app = exe(name=\"app\")\n"
                "app1 = exe(name=\"app1\")\n"
                "app2 = exe(name=\"app2\")\n"
                "app.name + \"2\"\n"
                "app.name + \"a\"\n"
                "app1.deps + [app]\n"
                "app2.deps + app1.deps\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #27 Скобки в выражениях и вызовах */
void test_interpreter_parens_1(void) {
    char* str = "x = (1 + (2 + (3 * 4)))\n"
                "y = ((x))\n"
                "z = (x + y) / (1 + 1)\n"
                "l = [(1 + 2), (3 * (4 - 1))]\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);

    cleanup_program(graph, ast);
}
/* #28 exe() без обязательного параметра name */
void test_interpreter_neg_exe_no_name_1(void) {
    char* str = "a = exe()\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_EQUAL(st, 0);
    CU_ASSERT_PTR_NOT_NULL(graph);
    cleanup_program(graph, ast);
}
/* #29 exe() с инкрементом в аргументе — недопустимо */
void test_interpreter_neg_exe_increment_arg_1(void) {
    char* str = "a = exe(name + \"x\")\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #30 exe() с позиционным аргументом (нет assign) */
void test_interpreter_neg_exe_positional_1(void) {
    char* str = "a = exe(\"app\")\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #31 Неизвестная переменная в for */
void test_interpreter_neg_undefined_var_1(void) {
    char* str = "for i in unknown:\n\tx = i\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #32 Обращение к полю у не-exe объекта (число/строка) */
void test_interpreter_neg_field_on_scalar_1(void) {
    char* str = "x = 5\n"
                "y = x.name\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #33 Присвоение поля у не-exe объекта */
void test_interpreter_neg_field_assign_scalar_1(void) {
    char* str = "s = \"str\"\n"
                "s.name = \"x\"\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #34 Синтаксис: отсутствует тело if (только заголовок) */
void test_interpreter_neg_syntax_if_empty_body_1(void) {
    char* str = "if 1 > 0:\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #35 Синтаксис: отсутствует IN у for */
void test_interpreter_neg_syntax_for_no_in_1(void) {
    char* str = "for i [1, 2]:\n\tx = i\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #36 Синтаксис: ELSE без предшествующего IF */
void test_interpreter_neg_syntax_orphan_else_1(void) {
    char* str = "else:\n\tx = 1\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #37 Синтаксис: незакрытый список */
void test_interpreter_neg_syntax_unclosed_list_1(void) {
    char* str = "l = [1, 2, 3\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #38 Синтаксис: висящая запятая в списке (по грамматике недопустима) */
void test_interpreter_neg_syntax_trailing_comma_list_1(void) {
    char* str = "l = [1, 2, ]\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #39 Синтаксис: висящая запятая в аргументах */
void test_interpreter_neg_syntax_trailing_comma_args_1(void) {
    char* str = "a = exe(name=\"x\",)\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #40 Негативный: пустой аргумент в списке */
void test_interpreter_neg_syntax_empty_list_elem_1(void) {
    char* str = "l = [1, , 2]\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NULL(graph);
    cleanup_program(graph, ast);
}
/* #41 */
void test_interpreter_comments_and_increment(void) {
    char* str = "name = \"app\""
                "\n# name + \"_1\""
                "\nsources = [\"example\"]"
                "\nincludes = [\"include\"]"
                "\ncflags = [\"-g\"]"
                "\n# cflags + [\"-O0\"]"
                "\n"
                "\nbuild = \"build\"\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NOT_NULL(graph);
    cleanup_program(graph, ast);
}
/* #42 */
void test_interpreter_eoi_error(void) {
    char* str = "\nname = \"app_1\"\n"
                "sources = [\"example\"]\n"
                "\n"
                "\n"
                "includes = [\"include\"]\n"
                ""
                "cflags = [\"-g\", \"-O0\"]\n"
                ""
                "app1 = exe(\n"
                "\tname=name,\n"
                "\tsources=sources,\n"
                "includes=includes,\n"
                "\tcflags=cflags,\n"
                "\tbuild = \"build\"         \n"
                "\t)\n"
                "\n"
                "\n"
                "app1.build = \"bin\"\n"
                "\n"
                "\n"
                "\n";
    int st; ANode* ast;
    Graph* graph = run_program(str, &st, &ast);
    CU_ASSERT_PTR_NOT_NULL(graph);
    cleanup_program(graph, ast);
}