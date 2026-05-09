/* -*- mode: c++ -*- */
#ifndef bioIfilter_h
#define bioIfilter_h

class bioIfilter;
class bioIdevice;
class aioifstream;


//
// Includes
//
#include <assert.h>

// Begin local includes
#include <bioHashTabuintvoidP.h>

//
// Class definition - bioIMarkerLog
//

class bioIMarkerLog
{
public:
    void  Add(uint marker, void* ptr)
    {
        // if marker == 0, then we're dealing with an object (not
        // ptr) which is being read into a pointer slot. So we
        // don't want to log this pointer.
        if (marker != 0)
            log_.Insert(marker, ptr);
    }

    bool LookUp(uint marker, void** ptr)
    {
        return log_.LookUp(marker, *ptr);
    }

    void  Clear(void)
    {
        log_.Clear();
    }

private:
    bioHashTabuintvoidP     log_;
};


//
// Class definition - bioIfilter
//

class bioIfilter
{
public:
    virtual ~bioIfilter();

    //
    // Ops to support graph marshalling
    //
    void AddMarker(uint marker, void* ptr)
    {
        log_.Add(marker, ptr);
    }

    bool LookUpMarker(void** ptr, uint* marker)
    {
        extract(*marker);
        return *marker ? log_.LookUp(*marker, ptr) : false;
    }

    bool LookUpMarker(void** ptr, uint marker)
    {
        return marker ? log_.LookUp(marker, ptr) : false;
    }

    void ClearMarkerLog()
    {
        log_.Clear();
    }

    //
    // Ops to support debugging what was written on a stream vs. what 
    // is later read
    //
    void BeginErrorChecking(const char* logFileName);
    void EndErrorChecking();
    void CheckLog(const char* kind);

protected:
    bioIfilter(bioIdevice& id) : idev(id) { }

private:
    bioIfilter(const bioIfilter&); // not implemented!

    bioIfilter& operator=(const bioIfilter&); // not implemented!

protected:
    virtual void extract(bool& arg) = 0;
    virtual void extract(char& arg) = 0;
    virtual void extract(unsigned char& arg) = 0;
    virtual void extract(short& arg) = 0;
    virtual void extract(unsigned short& arg) = 0;
    virtual void extract(int& arg) = 0;
    virtual void extract(unsigned int& arg) = 0;
    virtual void extract(float& arg) = 0;
    virtual void extract(double& arg) = 0;
    virtual void extract(char*& arg, uint) = 0;

public:
    virtual void extractVector(bool* arg, uint num) = 0;
    virtual void extractVector(char*, uint) = 0;
    void extractVector(signed char* vec, uint len) 
    {
        extractVector((char*)vec, len);
    }
    virtual void extractVector(unsigned char*, uint) = 0;
    virtual void extractVector(short*, uint) = 0;
    virtual void extractVector(unsigned short*, uint) = 0;
    virtual void extractVector(int*, uint) = 0;
    virtual void extractVector(unsigned int*, uint) = 0;
    virtual void extractVector(float*, uint) = 0;
    virtual void extractVector(double*, uint) = 0;

protected:
    virtual void longMove(char*, uint);
    virtual void shortMove(char*, uint);
    virtual void shortSwap(char*, uint);

public:
    bioIfilter& operator >> (bool& arg);
    bioIfilter& operator >> (char& arg);
    bioIfilter& operator >> (signed char& arg);
    bioIfilter& operator >> (unsigned char& arg);
    bioIfilter& operator >> (short& arg);
    bioIfilter& operator >> (unsigned short& arg);
    bioIfilter& operator >> (int& arg);
    bioIfilter& operator >> (unsigned int& arg);
    bioIfilter& operator >> (float& arg);
    bioIfilter& operator >> (double& arg);
    bioIfilter& operator >> (char*& arg);

protected:
    // marker log to mark pointers so can marshall graphs and shared structures
    bioIMarkerLog       log_; // 8, 8

private:
    bioIdevice& idev; // 24, 3
    aioifstream* ifs;
};


#endif  /*bioIfilter_h*/