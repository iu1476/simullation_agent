/* -*- mode: c++ -*- */
#ifndef odbSequenceFieldValue_h
#define odbSequenceFieldValue_h

// Begin local includes
#include <odbFieldValue.h>
#include <odbFieldValueList.h>
#include <odbSequenceFieldLocation.h>
#include <odbSequenceSubField.h>

#include <cowList.h>
// End local includes

COWLIST_DECL(odbFieldValueList, odbFieldValueListList);

//
// Forward declarations
//

class odbSubField;
class odbField;
class ddbFieldContainer;
class ddbAssembly;

class odbSequenceFieldValue 
{
friend class odbField;

public:
    odbSequenceFieldValue();

    int size() const;
    const odbFieldValue constGet(uint index) const; 
    const odbFieldValue operator[](uint index) const 
        { return  constGet(index); } 
    odbFieldValue get(uint index);

    const odbFieldValue value(uint index) const; 

    void append(const odbFieldValue& val);
    void append(odbSequenceFieldValue& vals);
    void append(const odbFieldValueList& vals);

    void clearAll();

private:
    bool m_orphaned;  // 0
    odbSequenceSubField m_subFieldCont; // 8
    odbFieldValueListList m_valListList; // 40  
    odbFieldValueList* m_FieldValueList;   //72 
    int m_searched; //80  20
    int m_subIndex; //84  21
    int m_numSubValue; //88  22
    int numSubField; //92 23
    int fieldValueSize;  //96  24

    void AssertSubFieldIsRead ( int subFieldIndex ) const;

public:    // undocumented and unsupported

    odbSequenceFieldValue& operator=(const odbSequenceFieldValue & rhs);
    odbSequenceFieldValue(const odbSequenceSubField& sfCon);
    void appendSubField(const odbSequenceInt& fieldKeys,
			const ddbFieldContainer& fc,
			const ddbAssembly& rootAssembly);
    void append(const odbSubField& subField);

    odbSequenceFieldLocation createLocations() const;
    odbSequenceString baseElementTypes() const;
    odbSequenceInt subFieldTypes() const;

    odbSequenceFieldValue getSubset(const odbEnum::odbResultPositionEnum p) const;
    odbSequenceFieldValue getSubset(const odbSet& ) const;
    odbSequenceFieldValue getSubset(const odbSequenceSequenceFloat& locCoord) const;
    odbSequenceFieldValue getSubset(const odbSectionPoint& ) const;
    odbSequenceFieldValue getSubset(const odbFieldLocation& ) const;
    odbSequenceFieldValue getSubset(const odbElement& e) const;
    odbSequenceFieldValue getSubset(const odbNode& n) const;
    odbSequenceFieldValue getSubset(const odbInstance& i) const;
    odbSequenceFieldValue getSubset(const QString& elementType) const;
    odbSequenceFieldValue getScalar(odbEnum::odbInvariantEnum i,
				     bool mayUseAlternate = false) const;
    odbSequenceFieldValue getScalar(QString componentLabel,
				     bool mayUseAlternate = false) const;

    // used in field.addData(field)
    bool IsOrphan() const;
    const odbSequenceSubField& SubField() const;
    inline int numSubFields() const { return numSubField; };

    // sorted values
    const odbFieldValueListList& FieldValueListList() const;
    const odbFieldValueList& FieldValueList( int subFieldIndex ) const;

    //
    void ClearAll() { clearAll(); }
};

#endif // #ifndef odbSequenceFieldValue_h
