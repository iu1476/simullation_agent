/* -*- mode: c++ -*- */
#ifndef omuDictPyObjectWrapper_h
#define omuDictPyObjectWrapper_h

//
// Begin Local Includes
//

#include <omuPrimDictionary.h>
#include <omuPrimStrDictionary.h>
#include <omuPrimIntDictionary.h>
#include <omuPrimVisitor.h>


//Forward declarations
class QString;

template <class T> class omuDictPyObjectWrapper;
typedef omuDictPyObjectWrapper<int> omuDictIntPyObjectWrapper;
typedef omuDictPyObjectWrapper<QString> omuDictStrPyObjectWrapper;

template <class T>
class omuDictPyObjectWrapper : public omuPrimDictionary<T>
{
  public:
    // Constructors, Destructor
    ~omuDictPyObjectWrapper();
    omuDictPyObjectWrapper();
    
    int Get(const omuDictStrPyObjectWrapper*&, const T&key) const;
    int Get(const omuDictIntPyObjectWrapper*&, const T&key) const;
    int Get(const omuPrimStrDictionary*&, const T&key) const;
    int Get(const omuPrimIntDictionary*&, const T&key) const;
    void Put(const omuDictIntPyObjectWrapper& value, const  T &key);
    void Put(const omuDictStrPyObjectWrapper& value, const  T &key);
    void Put(const omuPrimStrDictionary& value, const  T &key);
    void Put(const omuPrimIntDictionary& value, const  T &key);

    // Virtuals from the  base class.
    // The pre-instantiated instances will define these
    //
    virtual void Accept(omuPrimVisitor *);
    virtual omuPrimitive  *Copy () const;
    virtual char Kind() const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.
};

#endif  // #ifdef omu_DictPyObjectWrapper_h





