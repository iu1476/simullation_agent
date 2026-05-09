#ifndef gfwCreateExplorerItem_h
#define gfwCreateExplorerItem_h

#include <gfwExplorerFragmentVisitor.h>

class gfwExplorerFragment;
class gfwExplorerItem;
class gfwExplorerTree;

class gfwCreateExplorerItem : public gfwExplorerFragmentVisitor
{
public:
	gfwCreateExplorerItem(gfwExplorerTree* widget, gfwExplorerFragment* fragment);
	~gfwCreateExplorerItem();

	virtual gfwExplorerItem* operator()() { return item; }

public:
	virtual void visit(gfwContainerFragment*);
	virtual void visit(gfwSingletonFragment*);

private:

	gfwExplorerTree* widget;
	gfwExplorerItem* item;
};

#endif