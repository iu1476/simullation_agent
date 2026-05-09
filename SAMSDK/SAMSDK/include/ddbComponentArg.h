#ifndef ddbComponentArg_h
#define ddbComponentArg_h

// Begin local includes
#include <omiComplex.h>


enum ddbComponentType
{
    ddb_UNSET,
    ddb_DOUBLE,
    ddb_COMPLEX,
    ddb_FREED
};

class ddbComponentArg
{
public:

    ddbComponentArg(ddbComponentType type = ddb_UNSET);
    ddbComponentArg(double val);
    ddbComponentArg(const omiComplex& val);

    ~ddbComponentArg();

    void unset();
    void free();
    void setValue(double val);
    void setComplexValue(const omiComplex& cval);

    ddbComponentType type() const { return t; }
    double value() const { return val; }
    const omiComplex& complexValue() const { return compVal; }

    const ddbComponentArg& operator=(double val);
    const ddbComponentArg& operator=(const omiComplex& cval);

private:
    ddbComponentType t;
    double val;
    omiComplex compVal;
};

#endif