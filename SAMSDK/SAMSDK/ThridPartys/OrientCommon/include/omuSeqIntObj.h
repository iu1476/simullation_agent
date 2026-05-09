/* -*- mode: c++ -*- */
#ifndef omuSeqIntObj_h
#define omuSeqIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>
#include <cowListInt.h>

//
// Forward Declarations
//

class omuPrimitive;
class omuPrimVisitor;

class omuSeqIntObj : public omuInterfaceObj
{
public:
    //
    // Describe the Type to the omu_Interface.
    // Derived classes should be named XxxxArray
    static const char* TypeName() { return "SAMArray"; }

    // Constructors, Destructor
    omuSeqIntObj();
    omuSeqIntObj(omuOperationRules);
    omuSeqIntObj(const omuShortcut&);
    omuSeqIntObj(const omuShortcut&, omuOperationRules);

    virtual ~omuSeqIntObj();

    // Primitive interface
    //
    virtual QString AsString(int depth = 0) const;
    virtual QString AsRepr() const;

    //
    // Sequence Interface that derived sequence objects must implement.
    // These functions are called by pyt_SeqObject to implement  required
    // sequence methods that are part of python
    //
    virtual int               // Get the length of the sequence
        Length() const = 0;

    virtual  omuPrimitive*  //get a value from the sequence at given index
        Index(const int& _index) const = 0;

    virtual  omuPrimitive*  //create new sequence with range of values from 
        Slice(const int& _lo, const int& _hi) const = 0;  //original sequence

    virtual omuPrimitive*   //create new sequence which is original sequence
        Repeat(const int& _num)const = 0; //repeated n times

    virtual omuPrimitive*   //create new sequence which is original sequence
        Concat(omuSeqIntObj* _newSeq)const = 0; // "+" new sequence

    virtual int
        Remove(const int& _index) = 0;  //remove value from seq at given index

    virtual int                         //remove range of values from seq 
        RemoveSlice(const int& _lo, const int& _hi) = 0;

    //
    // Accecpt method that omuSeqIntObj must implement so sequence objects
    // can be visited by derived visitors.  When visited by the pyt visitor
    // a new pyt sequence object will be constructed so that python sequencing
    // methods can be performed.
    //
    virtual void Accept(omuPrimVisitor*);

    void RemoveDuplicates();

    //  accessor methods for index values
    void Subscripts(cowListInt& scr)const;
    void Subscripts(cowListInt&, int low, int hi)const;
    int  NumSubscr() const { return numSubscr; }

    // provide summary mechanism similar to dictionaries
    virtual omuPrimitive* Summary() const;

protected:

    // utility method to convert a given index based on the number of ranges 
    // and range of lows-highs.  This is used for slicing where an upper range
    // equal to the last subscript is valid since when slicing 0:3 you will
    // access subscripts 0, 1 and 2
    int  ConvertIndex(const int& _index) const;

    // utility method to convert a given index to be used for subscripting 
    // where the upper range is illegal
    int ConvertSubscrIndex(const int& _index) const;
    //make sure given index not already in validSubscr
    int IsUnique(const int& _index) const;

    //  the number of ranges, and the arrays of lows and highs are managed
    //  in the derived classes
    int numSubscr;
    cowListInt validSubscr;
};

#endif  // #ifdef omuSeqIntObj_h