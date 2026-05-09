#ifndef clsReadCollectionBase_h
#define clsReadCollectionBase_h

// End local includes

class clsReadCollectionBase
{
public:
	virtual ~clsReadCollectionBase();

	// signifies if list reader ownership passed to caller for deletion
	virtual bool NeedsDeletion() const;
};

#endif