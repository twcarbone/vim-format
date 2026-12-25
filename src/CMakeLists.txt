add_compile_options(
    -Wimplicit-fallthrough
    -Wsign-conversion
    -Werror
)

add_library(
    vimformat
    STATIC
    ASTParser.cpp
    ASTVisitor.cpp
    Analyzer.cpp
    Context.cpp
    Controller.cpp
    DocBuilder.cpp
    DocVisitor.cpp
    Exceptions.cpp
    Lexer.cpp
    Linux_x86_64_Intel.cpp
    Node.cpp
    NodeVisitor.cpp
    Renderer.cpp
    Scope.cpp
    Settings.cpp
    Source.cpp
    Symbol.cpp
    Token.cpp
    Tokens.cpp
    ast.cpp
    util.cpp
)

add_executable(
    vim-format
    main.cpp
)

target_include_directories(vimformat PUBLIC ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/src)

target_link_libraries(vim-format PUBLIC vimformat)
