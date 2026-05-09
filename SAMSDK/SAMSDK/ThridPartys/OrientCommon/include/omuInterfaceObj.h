#ifndef omuInterfaceObj_h
#define omuInterfaceObj_h

//
// Begin Local Includes
//

#include <omuPrimitive.h>
#include <omuShortcut.h>
#include <omnFixedString.h>
#include <QString>
#include <cowListString.h>
//
// Forward Declarations
//

class omuArguments;
class omuPrimWrapper;

//
// Class definition
//

enum omuPythonType
{
    omu_Interface,
    omu_Sequence,
    omu_Dictionary
};

enum omuOperationRules
{
    omu_Numeric,
    omu_PythonRules
};


class omuInterfaceObj : public omuPrimitive
{

public:
    //
    // Typedefs for methods, and GetMember functions
    //
    typedef omuPrimitive* (omuInterfaceObj::*methodFunc)(omuArguments&) const;
    typedef omuPrimitive* (omuInterfaceObj::*getmemberFunc)(void) const;
    typedef omuPrimitive* (omuInterfaceObj::*setmemberFunc)(omuArguments&) const;

    //
    // Typedef for type descriptor, member table, method table
    //    these tables should be statics in the derivatives of this class
    struct methodTable
    {
        const char* methodName;
        methodFunc method;
    };
    struct memberTable
    {
        const char* memberName;
        getmemberFunc getfunc;
        setmemberFunc setfunc;
    };

    // Destructor
    virtual ~omuInterfaceObj();

    // Define keyword names
    static const char* objectToCopyCmd();

    //
    // Describe the Type to the omu_Interface.
    //
    // Note: The Type Name of the derived class (the name of the Python Type)
    //       should be returned by a static method of the derived class 
    //       named TypeName().
    //       TypeName() should then be used as the first argument
    //       to DescribeType.
    //
    static const char* TypeName() { return "SAMObject"; }

    // The exposed type name is found by comparing the names in the
    // type hierarchy with those in the type registry
    QString ExposedTypeName() const;

    void DescribeType(const char*, const methodTable[] = 0, const memberTable[] = 0);

    //
    // Member and Method interface.
    //
    virtual bool IsMethod(const char*) const;

    virtual bool ShouldJournal(const QString& method) const;
    // This method is called by the python binding to determine if a 
    // method should be journaled. This method should not be called
    // by derived interface objects.

    virtual omuPrimitive* CallMethod(const char* path, const char* methodName, omuArguments& args) const;

    virtual omuPrimitive* GetMember(const char* memberName) const;

    virtual omuPrimitive* SetMember(const char* memberName, omuArguments& args) const;

    virtual void DeleteMember(const QString& memberName) const;

    //
    // return list with names of member/method functionsa
    //
    virtual cowListString MemberList() const;

    // The default implementation get the original member list and remove any members found in
    // the MemberExcludeListForQry.
    virtual cowListString MemberListForQry() const;

    //  This method can be implement to return a list of members to be bypassed during qry eval.
    //  The default implementation is to return an empty list
    virtual cowListString MemberExcludeListForQry() const;

    virtual cowListString MethodList() const;

    //
    // Instance Type
    //
    bool IsA(const char* type) const;

    //
    // Numeric type access methods
    //
    omuPythonType PythonType() { return pythonType; }
    omuOperationRules OperationRules() { return operationRules; }

    // Primitive interface
    //
    // Used by Python str(object)
    virtual QString AsString(int depth = 0) const;

    // Used by Python repr(object)
    virtual QString AsRepr() const;

    // The FullRepr method should be implemented in a derived class
    // if the object should accessed in only one particular way, and
    // the functionality cannot be implemented using a shortcut.
    // eg. the path to the XYPlot object should always be
    //            session.xyPlots[xyPlotName]
    //     even when it can be accessed in multiple ways, as shown
    //            xyp1 = session.XYPlot(xyPlotName)
    //            xyp2 = session.viewports[vpName].displayedObject
    // A shortcut provides similar functionality but not within the object.
    // This should also be implemented if the object repr changes during
    // the life of the object.
    virtual QString FullRepr() const;

    // The default is of the form <XxxXxxx object[ named 'abcde']>
    QString DefaultRepr() const;

    virtual bool operator==(const omuPrimitive&) const;

    QString TypeString() const; // used in TypeErrorExceptions.
    QString BaseType() const;

    // list of base type names starting at BaseType, not incl TypeString
    cowListString BaseTypes() const;

    virtual QString JournalVariable() const; // used for Temporaries


        // Get the shortcut for the object.
    // If not implemented in derived class, return base class shortcut.
    // The default shortcut returns empty string for path, but many
    // derived classes pass a shortcut to the base class omu_InterfaceObj.
    // Derived classes contain shortcut members of different types, 
    //   hence cannot use the Shortcut method of the derived class.
    virtual const omuShortcut& BaseShortcut() const;

    // BaseShortcutGetABC - Get Abstract Base Class of omu_Shortcut.
    // Interface objects that contain ddr_Shortcuts define BaseShortcutGetABC
    // because they are derived from omu_ShortcutBase, not omu_Shortcut.
    // The default implementation returns BaseShortcut().
    virtual const omuShortcutBase& BaseShortcutGetABC() const;

    // virtual method to allow derived interface objects to modify
    // command path used to trigger queries
    virtual QString CommandPath(const QString&, const QString&,omuArguments& args) const;

    //
// number methods on omu_InterfaceObj
//
    virtual omuInterfaceObj* Coerce(omuArguments&) const;
    virtual omuInterfaceObj* Cast(omuArguments&) const; //explicit cast method
    virtual omuPrimitive* Absolute() const;

    virtual omuPrimitive* AddOperation(omuInterfaceObj*) const;
    virtual omuPrimitive* SubOperation(omuInterfaceObj*) const;
    virtual omuPrimitive* MulOperation(omuInterfaceObj*) const;
    virtual omuPrimitive* DivOperation(omuInterfaceObj*) const;
    virtual omuPrimitive* UnaryNegative() const;

    // The default implementation of this method returns true
    // Reimplement this method in the dervied class if the number object
    // can take a value of 0.
    // eg. an xyData object can never be 0 since a zero-length xyData
    //     is forbidden. A fieldData object can be 0 if all the associated
    //     values in the fieldData object are 0.
    virtual int NonZero();

    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor*);

    //
    // Create an object wrapper for whole object queries
    // This method should only be called by the prim to obj visitor 
    // during query processing.  The memory is handed off to the
    // caller.  The caller should delete the wrapper when done.
    //
    virtual omuPrimWrapper* ConstGetWrapper() const;

    // implement weak reference (stale handle to object)
    virtual bool IsStale() const;
    virtual void SetStale(bool value);
    virtual int Compare(const omuInterfaceObj* obj) const;
    virtual int ComparePath(const QString& path) const;

protected:
    omuInterfaceObj(const omuShortcut&);
    omuInterfaceObj(const omuShortcut&, omuOperationRules,
        omuPythonType type = omu_Interface);

    omuInterfaceObj();
    omuInterfaceObj(omuOperationRules, omuPythonType type = omu_Interface);

    struct TypeDesc
    {
        TypeDesc()
            : className(""), methods(0), members(0) {};
        TypeDesc(const char* name, const methodTable* mtable, const memberTable* mbers)
            : className(name), methods(mtable), members(mbers) {}
        QString className;
        const methodTable* methods;
        const memberTable* members;
    };

    // Journaling Control functions 

    void DoNotJournal(const QString& method);
    // Interface objects that wish to
    // prevent journaling certain methods to the MDB journal file
    // (.jnl) should call this interface with the names of each method
    // that should not be journaled.
    // e.g.
    // MyIntObj::MyIntObj()
    // {
    //    DescribeType(...);
    //    DoNotJournal("foo");
    // }
    // The foo method of the MyIntObj will not be written to the 
    // MDB journal file.

    //
    // The inheritance hierarchy of the instance of the interface object
    // is described by this list of type object. There is a hard 
    // coded array to avoid the overhead of a list class, since we 
    // don't expect the hierarchy to be very deep.
    //
    // The type descriptions are kept in base class first order. element
    // 0 contains the most base class, element hierarchyDepth-1 holds the
    // most derived type description, and the actual type of this class.
    //
    TypeDesc typeHierarchy[10];
    int hierarchyDepth;

    omuOperationRules  operationRules;
    omuPythonType      pythonType;

    // Objects such as Material have members that do not always
    //    exist.  In these cases, the following flag should be set.
    bool checkForDynamicMembers;

    // Default empty method and member tables used by DefineType
    static methodTable emptyMethods[];
    static memberTable emptyMembers[];

    // The method names that appear in this list should not be journaled
    // to the MDB journal file.
    cowListString doNotJournalList;

    omuShortcut  shortcut;
    bool isStale; // set this when underlying object is deleted
};

#endif // !omu_InterfaceObj_h
