#pragma once

#include <sstream>

#include "ASTVisitor.h"

class Linux_x86_64_Intel : public ASTVisitor
{
public:
    Linux_x86_64_Intel(std::ostream& os = std::cout);
    ~Linux_x86_64_Intel() = default;

#define X(name) virtual void visit(const ast::name* ast);
    VISITED_AST_NODES
#undef X

private:
    size_t m_nNextLC;
    std::stringstream m_cRoData;
    std::stringstream m_cText;
};
