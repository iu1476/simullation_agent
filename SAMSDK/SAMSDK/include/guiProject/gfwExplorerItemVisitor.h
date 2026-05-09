/* -*- mode: c++ -*- */
#ifndef gfwExplorerItemVisitor_h
#define gfwExplorerItemVisitor_h

class gfwContainerItem;
class gfwGroupItem;
class gfwObjectItem;
class gfwSingletonItem;

// Begin local includes

// This class is a visitor interface for explorer items.
class gfwExplorerItemVisitor
{
public:
    virtual void visit(gfwContainerItem*) = 0;
    virtual void visit(gfwGroupItem*) = 0;
    virtual void visit(gfwObjectItem*) = 0;
    virtual void visit(gfwSingletonItem*) = 0;
};

#endif