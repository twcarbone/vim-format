#include <iostream>

#include "ASTParser.h"
#include "ASTVisitor.h"
#include "Controller.h"
#include "DocBuilder.h"
#include "DocVisitor.h"
#include "Lexer.h"
#include "Linux_x86_64_Intel.h"
#include "Renderer.h"

Controller::Controller(Context acContext) :
    m_cContext(acContext)
{
}

Controller::~Controller()
{
}

void Controller::compile()
{
    //
    // Tokenizing
    //

    Lexer lcLexer(m_cContext);
    lcLexer.tokenize();

    if (m_cContext.settings().StopAfterTokenizing)
    {
        for (const Token* pToken : lcLexer.tokens())
        {
            std::cout << *pToken << std::endl;
        }

        return;
    }

    //
    // Parsing
    //

    ASTParser lcParser(m_cContext, lcLexer.take_tokens());
    lcParser.parse();

    if (m_cContext.settings().StopAfterParsing)
    {
        ASTVisitor lcVisitor;
        lcParser.root()->accept(lcVisitor);

        return;
    }

    if (m_cContext.settings().Emit_Linux_x86_64_Intel)
    {
        Linux_x86_64_Intel lcEmitter;
        lcParser.root()->accept(lcEmitter);

        return;
    }

    //
    // Rendering
    //

    DocBuilder lcDocBuilder;
    lcParser.root()->accept(lcDocBuilder);

    if (m_cContext.settings().StopAfterDocBuilding)
    {
        DocVisitor lcDocVisitor;
        lcDocBuilder.root()->accept(lcDocVisitor);

        return;
    }

    Renderer lcRenderer;
    lcDocBuilder.root()->accept(lcRenderer);
}
