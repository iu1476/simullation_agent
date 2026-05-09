#ifndef clsWriteIntTableInt_h
#define clsWriteIntTableInt_h

// Begin local includes

// End local includes

class clsWriteIntTableInt
{
public:
	virtual ~clsWriteIntTableInt();

	virtual void Write(const int& key, const int& data) = 0;
};

#endif
