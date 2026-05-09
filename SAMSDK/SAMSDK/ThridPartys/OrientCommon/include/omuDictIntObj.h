/* -*- mode: c++ -*- */
#ifndef omuDictIntObj_h
#define omuDictIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

//
// Forward Declarations
//

class omuPrimitive;
class omuArguments;
class omuPrimVisitor;
class omuPrimList;
class omuPrimNumber;

//
// Class definition
//

class omuDictIntObj : public omuInterfaceObj
{
  public:
    //
    // Describe the Type to the omu_Interface.
    // This TypeName should be used for all DictIntObj's
    // ie derived classes should NOT call DescribeType
    // in their constructor.
    static const char * TypeName() { return "Repository"; }

    omuDictIntObj(): omuInterfaceObj(omu_PythonRules, omu_Dictionary) { }
    omuDictIntObj(const omuShortcut& sc) : omuInterfaceObj(sc,omu_PythonRules, omu_Dictionary){};

    virtual ~omuDictIntObj();
};

//
// Class definition
//

template <class T>
class omuDictIntObjABC : public omuDictIntObj
{
  public:
    virtual ~omuDictIntObjABC();

    //
    // Mapping (dictionary) Interface
    //
    virtual int Length() const = 0;	// Get the length of the map

    
    virtual omuPrimitive* Subscript(const T &key) const = 0;

    // Get the printable version of the key
    QString GetKeyAsString(const T &key) const;

    virtual int Assign(const T &key, omuPrimitive *value) = 0;

    virtual int Remove(const T &key) = 0;

    virtual bool ProcessDeltaQuery() const;

    //
    // Methods keys/values -  virtuals need to be redefined in derived dicts
    //
    virtual omuPrimList*    Values() const; 
    virtual cowList<T>      Keys() const = 0;
    virtual bool            HasKey(const T &key) const;
    virtual omuPrimList*    Items() const ;
    virtual omuPrimitive*   ChangeKey(const T &oldKey,const T &newKey) ;
    virtual omuPrimitive*   Summary() const ;
    virtual omuPrimitive*   SummaryRow(const T &key,int& index) const ;

    omuPrimList*            MyKeys() const;
    omuPrimList*            MyVals() const { return this->Values();}
    omuPrimList*            MyItems() const { return this->Items();}
    omuPrimNumber*          MyHasKey(omuArguments& args);
    omuPrimitive*           MyChangeKey(omuArguments& args);
    omuPrimitive*           MySummary() const { return this->Summary();}
    omuPrimitive*           MySummaryRow(const T &key,int& idx) const { return this->SummaryRow(key,idx);}

    //
    // Accept method. The pre-instantiated instances will define this
    //
    virtual void Accept(omuPrimVisitor* visitor);
    
    //
    // omuPrimitive interface
    //
    virtual QString AsString(int depth = 0) const;

    //
    // CommandPath is used to get path(s) for queries (omu_CmdHistory)
    //    Return an empty string for methods that do not change the model
    //
    QString CommandPath(const QString&path, const QString&method, omuArguments &args) const;
    
    omuDictIntObjABC();
    omuDictIntObjABC(const omuShortcut& sc);
};


#endif  // #ifdef omu_DictIntObj_h
