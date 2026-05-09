#ifndef clsAgentBlob_h
#define clsAgentBlob_h

// Begin local includes
#include <qglobal.h>
// End local includes

class clsAgentBlob
{
public:
	virtual ~clsAgentBlob();

	virtual qint64 Length() const = 0;
	virtual void Seek(const qint64& location) const = 0;

	virtual int Read(char* buffer, int count) const = 0;
	virtual void Write(const char* buffer, int count) = 0;

	virtual int ReadIntArray(int* data, int count) const = 0;
	virtual int ReadFloatArray(float* data, int count) const = 0;
	virtual int ReadDoubleArray(double* data, int count) const = 0;

	virtual void WriteIntArray(const int* data, int count) = 0;
	virtual void WriteFloatArray(const float* data, int count) = 0;
	virtual void WriteDoubleArray(const double* data, int count) = 0;

	// signifies if agent ownership passed to blob reader/writer for deletion
	virtual bool NeedsDeletion() const;
private:
};

#endif