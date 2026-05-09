#ifndef rfmIO_h
#define rfmIO_h

#include <QString>

class rfmIO
{
public:
	rfmIO();
	virtual ~rfmIO();
public:
	virtual bool ReadOnly() const = 0;
	virtual size_t Length() const = 0;
	virtual void Seek(size_t) = 0;
	virtual size_t Location() const = 0;
	virtual void Flush() = 0;
	virtual size_t Extend(size_t) = 0;

	virtual int Read(char*, int) = 0;
	virtual int Write(const char*, int) = 0;

	virtual int ReadIntArray(int*, int);
	virtual int ReadFloatArray(float*, int);
	virtual int ReadDoubleArray(double*, int);

	virtual void WriteIntArray(const int*, int);
	virtual void WriteFloatArray(const float*, int);
	virtual void WriteDoubleArray(const double*, int);

	virtual int ReadInt();
	virtual float ReadFloat();
	virtual double ReadDouble();
	virtual QString ReadFixedString(int);

	virtual void WriteInt(int);
	virtual void WriteFloat(float);
	virtual void WriteDouble(double);
	virtual void WriteFixedString(const QString&, int);
};

#endif