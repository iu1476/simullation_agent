#ifndef gfwPendingFragments_h
#define gfwPendingFragments_h

#include <gfwExplorerFragment.h>

class gfwPendingFragments;
COWLIST_ITER_DECL(gfwPendingFragments, gfwPendingFragmentsArray);

class gfwPendingFragments
{
public:
	gfwPendingFragments();
	gfwPendingFragments(const QString& path, gfwExplorerFragment* frag);
	gfwPendingFragments(const gfwPendingFragments&);
	~gfwPendingFragments();

public:
	const QString& Path() const { return path; }
	gfwExplorerFragmentArray& GetPendings() { return pendings; }
	const gfwExplorerFragmentArray& ConstGetPendings() const { return pendings;  }

public:
	virtual gfwPendingFragments& operator=(const gfwPendingFragments&);

private:
	QString path;
	gfwExplorerFragmentArray pendings;
};

#endif