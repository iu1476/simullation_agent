#ifndef rfmFileStatus_h
#define rfmFileStatus_h

// Begin local includes

class rfmFileStatus
{
public:
	enum RfmFileStatus 
	{ 
		NO_CHANGE, 
		REPLACED, 
		MODIFIED, 
		INACCESSIBLE, 
		BLOCKED 
	};
};

#endif
