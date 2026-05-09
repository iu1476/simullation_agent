/* -*- mode: c++ -*- */
#ifndef bioIOmemFilter_h
#define bioIOmemFilter_h

//
// Forward Declarations
//

class bioIOmemFilter;

//
// Includes
//
#include <sys/types.h>
#include <string.h>    // for memcpy

// Begin local includes

#include <bioOfilter.h>
#include <bioIfilter.h>
#include <bioBuffer.h>
#include <bioOmemoryDevice.h>
#include <bioImemoryDevice.h>

//
// Constants
//

//
// Class definition
//

class bioIOmemFilter : public bioOfilter, public bioIfilter
{
public:
    //
    // Constants
    //
    enum { CHUNKSIZE = 8192 };
    //
    // Friends
    //
    friend void bioinitialize(int&);  // so can initialize statics
    friend void biofinalize(int&);    // so can finalize   statics

//
// Constructors, Destructor
//
    bioIOmemFilter(size_t buffSize = CHUNKSIZE);
    virtual ~bioIOmemFilter();

    void Grow(size_t);

protected:
    // ofilt versions
    void longMove(const char* srcp, uint srclen);
    void shortMove(const char* srcp, uint srclen);

    // BUG!!! Ignore swap for now...
    void shortSwap(const char* srcp, uint srclen);

    // ifilt versions
    void longMove(char* destp, uint destlen);
    void shortMove(char* destp, uint destlen);
    void shortSwap(char* destp, uint destlen);

private:
    // not implemented!
    bioIOmemFilter(const bioIOmemFilter&);
    bioIOmemFilter& operator=(const bioIOmemFilter&);

    // cause both bioOfilter and bioIfilter want it
    static bioBuffer* buf_;

    // cause bioOfilter wants it
    static bioOmemoryDevice* odev_;

    // cause bioIfilter wants it
    static bioImemoryDevice* idev_;

    char* buffBeg_; // 96, 12
    char* buffEnd_; // 104, 13
    char* putPtr_; // 112, 14
    char* getPtr_; // 120, 15
    size_t chunkSize_; // 128, 16

protected:

    virtual void insert(const bool& arg);
    virtual void insert(const char& arg);
    virtual void insert(const unsigned char& arg);
    virtual void insert(const short& arg);
    virtual void insert(const unsigned short& arg);
    virtual void insert(const int& arg);
    virtual void insert(const unsigned int& arg);
    virtual void insert(const float& arg);
    virtual void insert(const double& arg);
    virtual void insert(const char* arg);

    // added these -umn
public:

    // Note: these are public because they can't be called via
    //       a binary op<< or op>> interface!

    void insertVector(const bool*, uint);
    void insertVector(const char*, uint);
    void insertVector(const unsigned char*, uint);
    void insertVector(const short*, uint);
    void insertVector(const unsigned short*, uint);
    void insertVector(const int*, uint);
    void insertVector(const unsigned int*, uint);
    void insertVector(const float*, uint);
    void insertVector(const double*, uint);

protected:

    void extract(bool& arg);
    void extract(char& arg);
    void extract(unsigned char& arg);
    void extract(short& arg);
    void extract(unsigned short& arg);
    void extract(int& arg);
    void extract(unsigned int& arg);
    void extract(float& arg);
    void extract(double& arg);
    void extract(char*& arg, uint len);

    //  Vector ops

public:

    // Note: these are public because they can't be called via
    //       a binary op<< or op>> interface!

    void extractVector(bool* arg, uint num);
    void extractVector(char* arg, uint num);
    void extractVector(unsigned char* arg, uint num);
    void extractVector(short* arg, uint num);
    void extractVector(unsigned short* arg, uint num);
    void extractVector(int* arg, uint num);
    void extractVector(unsigned int* arg, uint num);
    void extractVector(float* arg, uint num);
    void extractVector(double* arg, uint num);

};

#endif  // #ifdef bioIOmemFilter_h