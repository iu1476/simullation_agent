/* -*- mode: c++ -*- */
#ifndef omuListArrayInt_h
#define omuListArrayInt_h

// Begin local includes
#include <cowMapInt2ListInt.h>
#include <cowListInt.h>
#include <cowList.h>

class omuIntAndArrayInt
{
public:
    omuIntAndArrayInt(int Id, const cowListInt& Array)
        :id(Id), array(Array) {}
    omuIntAndArrayInt() :id(0) {};

    int id;
    cowListInt array;
};

COWLIST_ITER_DECL(omuIntAndArrayInt, omuListArrayIntImpl);


class omuListArrayInt : public omuListArrayIntImpl
{
public:
    omuListArrayInt() {};

    omuListArrayInt(const cowMapInt2ListInt& map);

    ~omuListArrayInt() {};

    int TotalLength() const;

    void Index(int global_index,
        int& local_index,
        int& instId,
        int& local_index_pos,
        int& instId_pos) const;

    // Gets entities from global_low to global_high-1 including the extremes
    omuListArrayInt Slice(int global_low,
        int global_high)const;

    void AppendOrMerge(const omuIntAndArrayInt& entry);
    void AppendOrMerge(const omuListArrayInt& lst);

    omuListArrayInt Compress()const;
    void RemoveDuplicates();

    void GetKeys(cowListInt&)const;

    void Print();
};
#endif //omu_ListArrayInt_h
