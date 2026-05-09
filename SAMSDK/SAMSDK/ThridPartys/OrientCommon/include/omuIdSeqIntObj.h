/* -*- mode: c++ -*- */
#ifndef omuIdSeqIntObj_h
#define omuIdSeqIntObj_h

//
// Begin Local Includes
//
#include <omuSeqIntObj.h>
#include <omuListArrayInt.h>

//
// Forward Declarations
//

class omuPrimitive;
class omuPrimVisitor;

class omuIdSeqIntObj : public omuSeqIntObj
{
public:

    //
    // Describe the Type to the omu_Interface.
    // This TypeName should be used for all SeqIntObj's
    // ie derived classes should NOT call DescribeType
    // in their constructor.
    static const char* TypeName() { return "InstanceSequence"; }

    // Constructors, Destructor
    omuIdSeqIntObj(); // deprecated to add shortcut
    omuIdSeqIntObj(omuListArrayInt _ids) // deprecated to add shortcut
        :ids(_ids) {};
    omuIdSeqIntObj(omuOperationRules); // deprecated to add shortcut
    omuIdSeqIntObj(const omuShortcut&);
    omuIdSeqIntObj(const omuShortcut& sc, omuListArrayInt _ids)
        :omuSeqIntObj(sc), ids(_ids) {};

    omuIdSeqIntObj(const omuShortcut&, omuOperationRules);

    virtual ~omuIdSeqIntObj();

    //
    // Sequence Interface that derived sequence objects must implement.
    // These functions are called by pyt_SeqObject to implement  required
    // sequence methods that are part of python
    //

    // Get the length of the sequence
    virtual int Length() const;

    // get a value from the sequence at given index
    virtual omuPrimitive* Index(const int& _index) const { return 0; }

    //create new sequence with range of values from original sequence
    virtual omuPrimitive* Slice(const int& _lo, const int& _hi) const { return  0; }

    //create new sequence which is original sequence repeated n times
    virtual omuPrimitive*
        Repeat(const int& _num)const { return  0; }

    //create new sequence which is original sequence "+" new sequence
    virtual omuPrimitive*
        Concat(omuSeqIntObj* _newSeq)const { return 0; }

    //remove value from seq at given index
    virtual int
        Remove(const int& _index) { return 0; }

    //remove range of values from seq 
    virtual int
        RemoveSlice(const int& _lo, const int& _hi) { return 0; }

    void RemoveDuplicates();

    //  accessor methods for index values
    void Subscripts(omuListArrayInt& _ids)const;
    void Subscripts(omuListArrayInt& _ids, int low, int hi)const;

    // gets the id if only one exists
    bool GetSingleInstanceId(int& instId)const;

protected:

    // utility method to convert a given index based on the number of ranges 
    // and range of lows-highs.  This is used for slicing where an upper range
    // equal to the last subscript is valid since when slicing 0:3 you will
    // access subscripts 0, 1 and 2
    int  ConvertIndex(const int& _index, bool for_slice = false,
        int length = -1) const;

    // utility method to convert a given index to be used for subscripting 
    // where the upper range is illegal

    void ConvertSubscrIndex(const int& in_index,
        int& index,
        int& instId,
        int length = -1) const;


    //make sure given index not already in validSubscr
    int IsUnique(const int& _index) const;

    //  the number of ranges, and the arrays of lows and highs are managed
    //  in the derived classes
    omuListArrayInt ids;
};

#endif  // #ifdef omu_IdSeqIntObj_h
