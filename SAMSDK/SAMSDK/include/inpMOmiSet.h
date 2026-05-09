#ifndef inpMOmiSet_h
#define inpMOmiSet_h

// This is an enhanced version of omiSet.  It carries additional
// methods and features which depend on cow.  (It is illegal for omni
// coding to refer to cow coding.)

// Begin local Includes

#include <omiSet.h>
#include <cowListInt.h>
#include <cowMap.h>
#include <QString>

class inpMOmiSetIT;

/////////////////////////////////////////////////////////////
// 
// The class is represented via two forms..
// a) has a single value that is stored in m_singleData
// b) has > 1 value stored in omiSet
// Valid states: 
// 1) m_singleData == INT_MAX && set == 0 (empty)
// 2) m_singleData != INT_MAX && set == 0 (single) OR
// 3) m_singleData == INT_MAX && set != 0 (many).
// Motivation : omiSets are expensive in terms of memory..
// 
////////////////////////////////////////////////////////////
class inpMOmiSet
{
    friend class inpMOmiSetIT;
public:
    inpMOmiSet();
    ~inpMOmiSet();
    inpMOmiSet(const inpMOmiSet&);
    inpMOmiSet(const cowListInt&);
    void Insert(int i);
    bool IsMember(int i) const;
    void Remove(int i);
    void Clear();
    int Size() const;
    inpMOmiSet& operator=(const inpMOmiSet& rhs);
    inpMOmiSet& operator+=(const inpMOmiSet& addset);
    inpMOmiSet& operator&=(const inpMOmiSet& andset);
    cowListInt ConstGetArrayCounterpart() const;
    void Merge(const cowListInt&);
    void Intersection(const inpMOmiSet&);
    void Remove(const cowListInt&);

private:
    void SwitchToOmiSet();
    void CheckState() const;
    omiSet* set;
    int m_singleData; // specialization to improve performance
    // when only 1 entity is present in the set.
};

class inpMOmiSetIT
{
public:
    inpMOmiSetIT(const inpMOmiSet& set);
    void First() { iter.First(); }
    bool IsDone() const { return iter.IsDone(); }
    void Next() { iter.Next(); }
    int CurrentItem() const { return iter.CurrentItem(); }
    ~inpMOmiSetIT() { if (m_single) delete m_single; m_single = 0; }

private:
    omiSetIT iter;
    omiSet* m_single; // temporary construct to hold a single value in omiSet
};

COWMAP_ITER_DECL(QString, inpMOmiSet, inpMMapString2BlkBitVect);

// numerically sorted iterator: instances are sorted in ascending order
// based on the smallest ID in each instance
class inpMMapString2BlkBitVectNSIT
{
public:
    inpMMapString2BlkBitVectNSIT(const inpMMapString2BlkBitVect&);
    ~inpMMapString2BlkBitVectNSIT();
    void First();
    void Next();
    bool IsDone() const;
    const QString& CurrentKey() const;
    const inpMOmiSet& CurrentValue() const;

private:
    inpMMapString2BlkBitVect newMap;
    inpMMapString2BlkBitVectIT* ptr2Iterator;
};

#endif
