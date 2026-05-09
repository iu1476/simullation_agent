/* -*- mode: c++ -*- */
#ifndef omuArguments_h
#define omuArguments_h

//
// Forward declarations
//
class QString;
class omiComplex;
class omuArguments;
class omuPrimEnumBase;
class omuPrimNone;
class omuPrimTuple;

//
// Begin Local Includes
//


#include <omuPrimStrDictionary.h>
#include <omuPrimTuple.h>

//
// Class definition
//
class omuArguments : public omuPrimTuple
{

public:
    omuArguments();
    omuArguments(int size);
    ~omuArguments();

    //
    // Virtuals from the base class.
    //
    virtual QString AsString(int depth=0) const;
    virtual QString AsRepr() const;

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const ;

    // Get and set the keyword dictionary
    void SetDict (omuPrimStrDictionary _dict) { keywordDict = _dict; }
    const omuPrimStrDictionary& GetDict ()const {return keywordDict;} 

    // Get values in order by type.  Just calls base class version.
    // Need to be redeclared to prevent virtual hiding

    virtual void Get(bool &);
    virtual void Get(qint8 &);
    virtual void Get(short &);
    virtual void Get(int &);
    virtual void Get(uint &);
    virtual void Get(double &);
    virtual void Get(QString &);
    virtual void Get(omiComplex&);
    virtual void Get(omuPrimTuple &);
    virtual void Get(omuPrimDictionary<int> &);
    virtual void Get(omuPrimDictionary<QString> &);
    virtual void Get(omuPrimEnumBase &);
    virtual void Get(omuPrimNone&);
    virtual void Get(cowListInt &);
    virtual void Get(cowListFloat&);
    virtual void Get(cowListString &);
    virtual void Get(cowListDouble&);
    virtual void Get(cowMapString2Float&);
    virtual const omuInterfaceObj *Get(
        const char *typeName,
        const omuInterfaceObj *def
        );

    // Get values by name.
    // With these simple types, the C++ compiler will do static type
    // checkin for the arguments, and choose the correct Get call
    // The Get call will first try to get the name from the dictionary
    // If found it will make sure the value is of the right type and assign 
    // the reference with the value. If it is not the correct type, it will
    // set the error flags, and NOT modify the reference.
    // Once a get result in a find in the dictionary it makes sure there are no
    // positional args left.  At the end it makes sure the dictionary is empty.
    // If it does not find it in the dictionary, it will try the tuple get.
    //
    // example call:
    // 
    //     int i = 5;   // default value for optional arguments;
    //     args.Begin();
    //     args.Optional()
    //     args.Get(i,"index");
    //     args.End();
    //
    virtual void Get(bool &,const QString &);
    virtual void Get(int &,const QString &);
    virtual void Get(double &,const QString &);
    virtual void Get(QString &,const QString &);
    virtual void Get(omiComplex&, const QString&);
    virtual void Get(omuPrimTuple &,const QString &);
    virtual void Get(omuPrimDictionary<int> &,const QString &);
    virtual void Get(omuPrimDictionary<QString> &,const QString &);
    virtual void Get(omuPrimEnumBase &,const QString &);
    virtual void Get(omuPrimNone&, const QString&);
    virtual void Get(cowListInt&,const QString &);
    virtual void Get(cowListFloat&,const QString &);
    virtual void Get(cowListString &,const QString &);
    virtual void Get(cowListDouble&,const QString &);
    virtual void Get(cowMapString2Float &,const QString &);
    virtual const omuInterfaceObj *Get(
        const char *typeName,
        const QString &,
        const omuInterfaceObj *def
        );

    
    // Put interface used to build an argument list for building a command
    // When the put interface is used the order of the keywords will be
    // preserved, so that the builder of a command has some control of
    // the order that the keywords will be journaled.
    virtual void Put(const int &,const QString &);
    virtual void Put(const bool &,const QString &);
    virtual void Put(const double &,const QString &);
    virtual void Put(const char *,const QString &);
    virtual void Put(const QString &,const QString &);
    virtual void Put(const omiComplex&, const QString&);
    virtual void Put(const omuPrimTuple &,const QString &);
    virtual void Put(const omuPrimDictionary<int> &,const QString &);
    virtual void Put(const omuPrimDictionary<QString> &,const QString &);
    virtual void Put(const omuPrimExpr&, const QString&);
    virtual void Put(const omuPrimEnumBase&, const QString&);
    virtual void Put(const omuPrimNone &,const QString &);
    virtual void Put(const omuInterfaceObj &,const QString &);
    virtual void Put(const cowListString&,const QString &);
    virtual void Put(const cowListInt&,const QString &);

    virtual void Put(qint8 );
    virtual void Put(short );
    virtual void Put(int );
    virtual void Put(bool );
    virtual void Put(uint );
    virtual void Put(const QString &);
    virtual void Put(omiComplex&);
    virtual void Put(const char *);

    virtual void Put(double );
    virtual void Put(const omuPrimExpr&);
    virtual void Put(const omuPrimTuple &);  // copy a tuple (shallow copy)
    //copy a dictionary (shallow copy)
    virtual void Put(const omuPrimDictionary<int>&);
    //copy a dict(shallow copy)
    virtual void Put(const omuPrimDictionary<QString>&);
    virtual void Put(omuInterfaceObj *); // borrow an interface pointer
    virtual void Put(omuPrimitive *);    // adopt a primitive pointer
    virtual void Put(const omuPrimEnumBase&);
    virtual void Put(const omuPrimNone &);
    virtual void Put(const cowListString&);
    virtual void Put(const cowListInt &);
    


    // Redefine begin and end to do extra processing for args
    // afterwards call base class begin/end

    virtual void Begin();    // begin pulling args, copy dictionary

    // end pulling args, do dictionary error checks
    // the nestingStr argument used to pass a suffix to the error msg when
    //     parsing a tuple inside another. i.e. " of arg 3"
    virtual void End(QString nestingStr="");
  
    bool Error() const;   // Returns True if there was an error in the previous
                          // set of gets. (used to implement overloading)
    bool Alternative(); // another form of overloading, allows the client to
                        // re-try the previous get.
    bool ErrorOnPrevious() const;
    // Accessor
    
    cowListString KeywordList() { return keywordList; }

private:
    //keyword dict that may be passed
    omuPrimStrDictionary keywordDict; // 160
    //list of keys in keywordDict used during parsing    
    cowListString        keywordList; // 248
    cowListString        keywordOrder; // 280

    int          reqFound;   // 344, 86 number of required arguments using keywords
                             // that are found in the argument list
    int          getError;      // 348, 87 error in getting from dictionary
    QString   errorKeyword;  // 352, 44; 360, 45 keyword with the error.
    int optionalKeywordError; // 368, 92 set when a keyword is not found
    // in the keyword dict for an optional arugment. used for alternative.

    void SetTypeError(const QString &kwd, const QString &Expected);
    void SetKeywordError(const QString &kwdExpected);
    void IncrementCursor(const QString &name);

};

#endif  // #ifdef omu_Arguments_h
