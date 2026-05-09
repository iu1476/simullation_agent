/* -*- mode: c++ -*- */
#ifndef bioOinternalFilter_h
#define bioOinternalFilter_h

#ifdef    InterfacePragma
#pragma   interface
#endif  /*InterfacePragma*/

// Begin local includes
#include <bioOfilter.h>


class bioOinternalFilter : public bioOfilter
{
public:
    ~bioOinternalFilter();
    bioOinternalFilter(bioOdevice&);

private:
    bioOinternalFilter(const bioOinternalFilter&); // not implemented!

    bioOinternalFilter& operator=(const bioOinternalFilter&); // not implemented!

protected:
    void insert(const bool& arg);
    void insert(const  char& arg);
    void insert(const unsigned char& arg);
    void insert(const  short& arg);
    void insert(const unsigned short& arg);
    void insert(const  int& arg);
    void insert(const unsigned int& arg);
    void insert(const float& arg);
    void insert(const double& arg);
    void insert(const char* arg);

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
};


#endif  /*bioOinternalFilter_h*/
