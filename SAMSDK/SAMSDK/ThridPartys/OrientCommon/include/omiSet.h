#ifndef omiSet_h
#define omiSet_h

// Begin local Includes
#include <omiBlkBitVect.h>
#include <omiBlkBitVectTrav.h>

class omiSetIT;

class omiSet
{
    friend class omiSetIT;

public:

    omiSet() {}

    void Insert(int i);
    bool IsMember(int i) const;
    void Remove(int i);
    void Clear();
    int Size() const;
    omiSet& operator+=(const omiSet& addset);
    omiSet& operator&=(const omiSet& andset);

protected:

    omiBlkBitVect posNums;  // including zero
    omiBlkBitVect negNums;
};

class omiSetIT
{
public:

    omiSetIT(const omiSet& set);
    void First();
    bool IsDone() const;
    void Next();
    int CurrentItem() const;

private:

    omiBlkBitVectTrav posIter;
    omiBlkBitVectTrav negIter;
};

#endif
