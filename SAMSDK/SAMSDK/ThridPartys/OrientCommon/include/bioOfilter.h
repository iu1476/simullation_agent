/* -*- mode: c++ -*- */
#ifndef   bioOfilter_h
#define   bioOfilter_h

//
// Forward Declarations
//

class bioOfilter;
class bioOdevice;
class aioofstream;

//
// Includes
//
#include <assert.h>

// Begin local includes
#include <bioHashTabvoidPuint.h>

class bioOPointerLog
{
public:
    // MUST not use 0 for nextmarker, since 0 is output as the
    // value of a marker when marshalling an object
    // (non-pointer). Outputting a marker allows the object to be
    // read in as a pointer if need be.
    bioOPointerLog() : nextmarker_(1) { }

    uint Add(void* ptr)
    {
        uint marker;
        assert(nextmarker_ != 0);
        log_.Insert(ptr, nextmarker_++);
        log_.LookUp(ptr, marker);
        return marker;
    }

    bool LookUp(void* ptr, uint& marker)
    {
        return log_.LookUp(ptr, marker);
    }

    void   Clear()
    {
        log_.Clear(); nextmarker_ = 1;
    }

private:
    bioHashTabvoidPuint   log_;
    uint                   nextmarker_;
};

//
// Class definition - bioOfilter
//

class bioOfilter
{
public:
    virtual ~bioOfilter();

    //
    // Ops to support graph marshalling
    //
    uint AddPtr(void* ptr)
    {
        return log_.Add(ptr);
    }

    bool OutputPtr(void* ptr)
    {
        uint marker; bool res;
        if ((res = log_.LookUp(ptr, marker)) == false)
            marker = log_.Add(ptr);
        insert(marker);
        return res;
    }

    void ClearPtrLog()
    {
        log_.Clear();
    }

    //
    // Ops to support debugging what was written on a stream vs. what 
    // is later read
    //
    void BeginErrorLogging(const char* logFileName);
    void EndErrorLogging();
    void LogWrite(const char* kind);

protected:
    bioOfilter(bioOdevice& d) : odev(d) { }

private:
    bioOfilter(const bioOfilter&); // not implemented!

    bioOfilter& operator = (const bioOfilter&); // not implemented!

protected:
    virtual void insert(const bool& arg) = 0;
    virtual void insert(const  char& arg) = 0;
    virtual void insert(const unsigned char& arg) = 0;
    virtual void insert(const  short& arg) = 0;
    virtual void insert(const unsigned short& arg) = 0;
    virtual void insert(const  int& arg) = 0;
    virtual void insert(const unsigned int& arg) = 0;
    virtual void insert(const float& arg) = 0;
    virtual void insert(const double& arg) = 0;
    virtual void insert(const char* arg) = 0;

    virtual void longMove(const char*, uint);
    virtual void shortMove(const char*, uint);
    virtual void shortSwap(const char*, uint);

    // added these -umn
public:

    // Note: these are public because they can't be called via
    //       a binary op<< or op>> interface!

    virtual void insertVector(const bool*, uint) = 0;
    virtual void insertVector(const char*, uint) = 0;
    virtual void insertVector(const unsigned char*, uint) = 0;
    virtual void insertVector(const short*, uint) = 0;
    virtual void insertVector(const unsigned short*, uint) = 0;
    virtual void insertVector(const int*, uint) = 0;
    virtual void insertVector(const unsigned int*, uint) = 0;
    virtual void insertVector(const float*, uint) = 0;
    virtual void insertVector(const double*, uint) = 0;

public:
    bioOfilter& operator << (const  bool& arg) 
    {
        return insert(arg), * this;
    }

    bioOfilter& operator << (const  char& arg) 
    {
        return insert(arg), * this;
    }

    bioOfilter& operator << (const unsigned char& arg) 
    {
        return insert(arg), * this;
    }

    bioOfilter& operator << (const  short& arg) 
    {
        return insert(arg), * this;
    }

    bioOfilter& operator << (const unsigned short& arg) 
    {
        return insert(arg), * this;
    }

    bioOfilter& operator << (const  int& arg) 
    {
        return insert(arg), * this;
    }

    bioOfilter& operator << (const unsigned int& arg) 
    {
        return insert(arg), * this;
    }

    bioOfilter& operator << (const float& arg) 
    {
        return insert(arg), * this;
    }

    bioOfilter& operator << (const double& arg) 
    {
        return insert(arg), * this;
    }

    bioOfilter& operator << (const char* arg) 
    {
        return insert(arg), * this;
    }

protected:
    bioOPointerLog  log_; // 8, 1

private:
    bioOdevice& odev; // 32, 4
    aioofstream* ofs;
};


#endif  /*bioOfilter_h*/
