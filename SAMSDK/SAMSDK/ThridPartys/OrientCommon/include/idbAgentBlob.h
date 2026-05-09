#ifndef idbAgentBlob_h
#define idbAgentBlob_h

// Begin local includes
#include <clsAgentBlob.h>
// End local includes

class bioIfilter;
class bioOfilter;

class idbAgentBlob : public clsAgentBlob
{
public:
    idbAgentBlob(bioOfilter& filt);
    idbAgentBlob(bioIfilter& filt);
    virtual ~idbAgentBlob();


    virtual qint64 Length() const;
    virtual void Seek(const qint64& location) const;

    virtual int Read(char* buffer, int count) const;
    virtual void Write(const char* buffer, int count);

    virtual int ReadIntArray(int* data, int count) const;
    virtual int ReadFloatArray(float* data, int count) const;
    virtual int ReadDoubleArray(double* data, int count) const;

    virtual void WriteIntArray(const int* data, int count);
    virtual void WriteFloatArray(const float* data, int count);
    virtual void WriteDoubleArray(const double* data, int count);

    // signifies if agent ownership passed to blob reader/writer for deletion
    virtual bool NeedsDeletion() const;
private:
    bioIfilter* ifilt;
    bioOfilter* ofilt;

    char* buffer;
    uint bufLoc;
    uint bufSize;  // size of buffer
    uint bufLength;// length of data actually written

    void increaseBuf();
};
#endif  // #ifdef idbAgentBlob_h
