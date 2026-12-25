#pragma one

#include "ASTVisitor.h"

class Linux_x86_64_Intel : public ASTVisitor
{
public:
#define X(name) virtual void visit(const ast::name* ast);
    VISITED_AST_NODES
#undef X
};
