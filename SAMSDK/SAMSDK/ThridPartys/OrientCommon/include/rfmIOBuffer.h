#ifndef rfmIOBuffer_h
#define rfmIOBuffer_h

#include <rfmIOS.h>

class rfmIOBuffer : public rfmIOS
{
public:
	rfmIOBuffer(rfmIOS* is, int bufferSz);
	virtual ~rfmIOBuffer();

public:
	virtual bool ReadOnly() const;
	virtual size_t Length() const;
	virtual void Seek(size_t);
	virtual size_t Location() const;
	virtual void Flush();
	virtual size_t Extend(size_t);
	virtual int Read(char*, int);
	virtual int Write(const char*, int);
	virtual int ReadIntArray(int*, int);
	virtual int ReadFloatArray(float*, int);
	virtual int ReadDoubleArray(double*, int);
	virtual void WriteIntArray(const int*, int);
	virtual void WriteFloatArray(const float*, int);
	virtual void WriteDoubleArray(const double*, int);

	virtual QString ReadFixedString(int);

	virtual rfmStringManager& StringManager() const;
	virtual int ReadStringArray(QString*, int);
	virtual void WriteStringArray(const QString*, int);

private:
	int PrepRead(int, int);
	void BufferBeginRead();
	void BufferEndRead();

	void PrepWrite(int, int);
	void BufferBeginWrite();
	void BufferEndWrite();

private:
	void LocalFlush();

private:
	rfmIOS* m_IOS; // 16, 2
	int m_BufferArraySize; // 24, 6
	int m_BufferIndex; // 28, 7
	int m_BufferLength; // 32, 8
	size_t m_Location; // 40, 5
	char* m_Buffer; // 48, 6
	char* m_TempBufferPtr; // 56, 7
	int m_ElementNumber; // 64, 16
	int m_Mode;// 68, 17
};

#endif