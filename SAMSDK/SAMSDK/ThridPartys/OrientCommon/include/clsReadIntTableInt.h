#ifndef clsReadIntTableInt_h
#define clsReadIntTableInt_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//   
//
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

// End local includes

class clsReadIntTableInt
{
public:
	virtual ~clsReadIntTableInt();

	virtual int Size(void) = 0;
	virtual int Next(void) = 0;
	virtual int Read(void) = 0;
	virtual int ReadKey(void) = 0;
};

#endif