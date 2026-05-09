/*   -*- mode: c++ -*-   */
#ifndef omuPyObjectWrapper_h
#define omuPyObjectWrapper_h

// Begin local includes
#include <omuPrimPath.h> 
#include <omuPrimStrDictionary.h>
#include <omuPrimString.h>
#include <omuDictIntPyObjectWrapper.h>
#include <omuDictStrPyObjectWrapper.h>

//////// class declaration ////////
//
class omuPyObjectWrapper : public omuPrimitive
{
public: 
    omuPyObjectWrapper();
    virtual ~omuPyObjectWrapper();


// Data Access functions
   
  //virtual void InitSymbolicConstantsDictAndTypes(void) =0;
    virtual cowListString MemberList() const =0;
    virtual omuPrimitive *GetMember(const char *memberName) = 0;

    // virtuals from the base class.
    virtual QString AsString(int depth=0) const =0;
    virtual bool operator==(const omuPrimitive &) const =0;
    virtual void Accept(omuPrimVisitor *) = 0;
    virtual omuPrimitive  *Copy () const = 0;
    virtual QString TypeString() const = 0; // used in TypeErrorExceptions.

private:
    omuPyObjectWrapper(const omuPyObjectWrapper&);
    omuPyObjectWrapper& operator=(const omuPyObjectWrapper&);
};

#endif /* omu_PyObjectWrapper_h */

