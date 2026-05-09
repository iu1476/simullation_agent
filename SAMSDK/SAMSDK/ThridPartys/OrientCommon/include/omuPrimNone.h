#ifndef omuPrimNone_h
#define omuPrimNone_h

class omuPrimVisitor;

//
// Begin Local Includes
//

#include <omuPrimitive.h>

class omuPrimNone : public omuPrimitive
{
  public:
    // Constructors, Destructor
    omuPrimNone() 
	: isSet(false), omuPrimitive('n') {};

    // virtuals from the base class.
    virtual QString AsString(int depth=0) const;
    virtual bool operator==(const omuPrimitive &) const;
    virtual void Accept(omuPrimVisitor *);
    virtual omuPrimitive  *Copy () const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.

    // operator so that the test 
    // if (None) will work
    operator bool() const {return isSet;}

    void Set() {isSet=true;}

  private:
    bool isSet; //true only if the a python None is read from a argument list.
};




#endif  // #ifdef omu_PrimNone_h
