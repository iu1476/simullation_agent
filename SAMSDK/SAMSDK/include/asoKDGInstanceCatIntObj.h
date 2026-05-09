/* -*- mode: c++ -*- */
#ifndef asoKDGInstanceCatIntObj_h
#define asoKDGInstanceCatIntObj_h

//
// Begin Local Includes
//

#include <dgpKDGInstanceCatIntObj.h>

class asoKDGInstanceCatIntObj : public dgpKDGInstanceCatIntObj
{
public:
    // Constructors, Destructor
    asoKDGInstanceCatIntObj(const omuShortcut&, int vpId, const QString& lyrName);
    asoKDGInstanceCatIntObj(const asoKDGInstanceCatIntObj& copy);
    ~asoKDGInstanceCatIntObj();

    // Used for dynamic typing.
    static const char* TypeName();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

protected:
    virtual const dgpKDisplayGroupInstanceCat* ConstDGCat() const;
    virtual dgpKDisplayGroupInstanceCat* DGCat() const;
};

#endif  // #ifdef asoKDGInstanceCatIntObj_h