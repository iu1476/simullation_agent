#ifndef clsWriteCollectionBase_h
#define clsWriteCollectionBase_h

// Begin local includes

// End local includes

class clsWriteCollectionBase
{
public:
	virtual ~clsWriteCollectionBase();

	// signifies if list writer ownership passed to caller for deletion
	virtual bool NeedsDeletion() const;
};

#endif