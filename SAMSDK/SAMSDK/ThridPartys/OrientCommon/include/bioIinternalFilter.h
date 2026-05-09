/* -*- mode: c++ -*- */
#ifndef bioIinternalFilter_h
#define bioIinternalFilter_h

#ifdef    InterfacePragma
#pragma   interface
#endif  /*InterfacePragma*/


//
// Forward Declarations
//

class bioIinternalFilter;


//
// Includes
//

// Begin local includes

#include <bioIfilter.h>


//
// Class definition - bioIinternalFilter
//

class bioIinternalFilter : public bioIfilter
{
public:
    ~bioIinternalFilter();
    bioIinternalFilter(bioIdevice&);

private:
    bioIinternalFilter(const bioIinternalFilter&); // not implemented!

    bioIinternalFilter& operator=(const bioIinternalFilter&); // not implemented!

protected:
    void    extract(bool& arg);
    void    extract(char& arg);
    void    extract(unsigned char& arg);
    void    extract(short& arg);
    void    extract(unsigned short& arg);
    void    extract(int& arg);
    void    extract(unsigned int& arg);
    void    extract(qint64& arg);
    void    extract(quint64& arg);
    void    extract(float& arg);
    void    extract(double& arg);
    void    extract(char*& arg, uint);

    void    extractVector(bool*, uint);
    void    extractVector(char*, uint);
    void    extractVector(unsigned char*, uint);
    void    extractVector(short*, uint);
    void    extractVector(unsigned short*, uint);
    void    extractVector(int*, uint);
    void    extractVector(unsigned int*, uint);
    void    extractVector(qint64*, uint);
    void    extractVector(quint64*, uint);
    void    extractVector(float*, uint);
    void    extractVector(double*, uint);
};


#endif  /*bioIinternalFilter_h*/
