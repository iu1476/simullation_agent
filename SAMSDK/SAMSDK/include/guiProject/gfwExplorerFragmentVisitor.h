/* -*- mode: c++ -*- */
#ifndef gfwExplorerFragmentVisitor_h
#define gfwExplorerFragmentVisitor_h

class gfwContainerFragment;
class gfwSingletonFragment;

// Begin local includes

// This class is a visitor interface for explorer fragments.
class gfwExplorerFragmentVisitor
{
public:
    virtual void visit(gfwContainerFragment*) = 0;
    virtual void visit(gfwSingletonFragment*) = 0;
};

#endif