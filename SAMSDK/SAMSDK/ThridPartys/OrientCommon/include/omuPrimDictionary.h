#ifndef omuPrimDictionary_h
#define omuPrimDictionary_h

//
// Begin Local Includes
//

#include <omuPrimitiveCowList.h>
#include <cowList.h>
#include <cowMap.h>
#include <clsxcBtree.h>
#include <cow2DArray.h>
#include <cowListFloat.h>
#include <cowListInt.h>
#include <cowListString.h>
#include <cowListDouble.h>
#include <cowMapString2Float.h>
#include <cowBtreeUtils.h>

//
// Forward Declarations
//
template <class T> class omuPrimDictionary;
typedef omuPrimDictionary<int> omuPrimIntDictionary;
typedef omuPrimDictionary<QString> omuPrimStrDictionary;

class omuInterfaceObj;
class omuPrimTuple;
class omuPrimNone;
class omuPrimPath;
class omuPrimExpr;
class omiComplex;
class omuPrimEnumBase;

//
// Class definition
//

class omuPrimDictionaryBase  :  public omuPrimitive
{
protected:
  char m_Represents; // Dictionary is used to represent dictionaries and objects
                     // possible values: 
                     // S (represents a dictionary of strings)
                     // I (represents a dictionary of integers) 
                     // O (represents a dictionary of objects (memberName, value))
                     // this was introduced to fix the representation of lists of dictionaries
                     // eg. mdb.customData.test=[{1:"one"}]
                     // for customization project see gex_SeqIntQueryObject
                     // Before this fix the gex_SeqIntQuery::Subscript method was assuming that
                     // if the i element of the list was a of context '{' it was a dict of 
                     // objects 
public:
    
    char Represents() { return m_Represents;}

    // Constructors, Destructor
    virtual ~omuPrimDictionaryBase();

    omuPrimDictionaryBase(char type = '{',char represents = 'O');

    virtual char Kind() const = 0;

    virtual QString TypeString() const; // used in TypeErrorExceptions.
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:
    // Messaging/Database interface
    omuPrimDictionaryBase(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;

};
// Do not instantiate for abstract class 'omu_PrimDictionaryBase'


template <class T>
class omuPrimDictionary  :  public omuPrimDictionaryBase
{
  public:
    // Constructors, Destructor
    virtual ~omuPrimDictionary();
    omuPrimDictionary(const cowBtree<T,omuPrimitiveCOW>& _dict, char type = '{', char represents = 'O')
      : omuPrimDictionaryBase(type, represents), dict(clsxcBtreeFromCow<T, omuPrimitiveCOW, omuPrimitive>(_dict, (omuPrimitive*)0))
    {

    }
    
    omuPrimDictionary(char type='{',char represents='O');


    int Length() const {return dict.Size();}    // Get the length of the map
    //
    // Get values by type given a key.  
    // If everything OK 1 is returned else 0
    // To distinguished between not found and error in type use IsMember
    //
    int Get(int& , const T& key)const;
    int Get(bool& , const T& key)const;
    int Get(uint & , const  T &key)const;
    int Get(double & , const  T &key)const;
    int Get(const char *& , const  T &key)const;
    int Get(QString& , const  T &key)const;
    int Get(omiComplex&, const  T& key)const;
    int Get(omuPrimTuple & , const  T &key)const;
    int Get(omuPrimEnumBase & , const  T &key)const;
    int Get(omuPrimNone&, const  T& key)const;
    int Get(omuPrimIntDictionary& , const  T &key)const;
    int Get(omuPrimStrDictionary& , const  T &key)const;
    int Get(const omuInterfaceObj*& , const  T &key)const;
    int Get(cowListInt &,const T &key)const;
    int Get(cowListFloat &,const T &key)const;
    int Get(cowListString &,const T &key)const;
    int Get(cowListDouble &,const T &key)const;
    int Get(cowMapString2Float&,const T &key)const;

    //  Get method to return primitive reference given a key.
    //  Caller should check IsMember for the key first otherwise get assert
    const omuPrimitive & Get(const T &key)const;

    //
    // Assign values by type to the given key.
    //
    void Put(int value, const  T &key);
    void Put(bool value, const  T &key);
    void Put(uint value, const  T &key);
    void Put(double value, const  T &key);
    void Put(const char * value, const  T &key);
    void Put(const QString & value, const  T &key);
    void Put(const omiComplex& value, const  T& key);
    void Put(const omuPrimPath& value, const  T& key);
    void Put(const omuPrimExpr& value, const  T& key);
    void Put(const omuPrimTuple & value, const  T &key);
    void Put(const omuPrimEnumBase & value, const  T &key);
    void Put(const omuPrimNone& value, const  T& key);
    void Put(const omuPrimIntDictionary& value, const  T &key);
    void Put(const omuPrimStrDictionary& value, const  T &key);
    void Put(const cowListString& value, const T &key);
    void Put(const omuPrimitive & , const  T &key);

    bool Remove(const T& key) { return dict.Remove(key); }

    bool IsMember (const T& key) const { return dict.IsMember(key); }

    cowList<T> Keys () const
    { return cowBtreeUtils<T, omuPrimitiveCOW>::cowKeys(dict); }
    
    omuPrimitiveCowList Values() const
    {
        omuPrimitiveCowList tmp;
        tmp = cowBtreeUtils<T, omuPrimitiveCOW>::cowValues(dict);
        return tmp;
    }

    //
    // Virtuals from the  base class.
    // The pre-instantiated instances will define these
    //
    virtual QString AsString(int depth=0) const ;
    virtual QString AsRepr() const ;
    virtual bool operator==(const omuPrimitive &) const;
    virtual void Accept(omuPrimVisitor *);
    virtual omuPrimitive  *Copy () const;
    virtual char Kind() const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

protected:
    clsxcBtree<T, omuPrimitiveCOW, omuPrimitive> dict;

public:

    // Messaging/Database interface
    omuPrimDictionary(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


#endif  // #ifdef omu_PrimDictionary_h





