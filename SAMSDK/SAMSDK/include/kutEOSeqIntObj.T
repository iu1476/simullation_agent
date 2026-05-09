/* -*- mode: c++ -*- */
#ifndef kutEOSeqIntObj_T
#define kutEOSeqIntObj_T

#include <kutEOSeqIntObj.h>
#include <basBasis.h>
#include <basMdb.h>
#include <basNewModel.h>

#include <basShortcut.T>

template <class Seq, class ItemIntObj>
kutEOSeqIntObj<Seq, ItemIntObj>::kutEOSeqIntObj(const basShortcut<Seq>& sc)
    : omuSeqIntObj(sc), m_shortcut(sc)
{

}

template <class Seq, class ItemIntObj>
omuPrimitive* kutEOSeqIntObj<Seq, ItemIntObj>::Copy() const
{
    return new kutEOSeqIntObj<Seq, ItemIntObj>(*this);
}

template <class Seq, class ItemIntObj>
int kutEOSeqIntObj<Seq, ItemIntObj>::Length() const
{
    const basMdb& mdb = basBasis::Instance()->Fetch();
    const Seq& seq = m_shortcut.ConstGet(mdb);
    
    return seq.Length();
}


template <class Seq, class ItemIntObj>
omuPrimitive* kutEOSeqIntObj<Seq, ItemIntObj>::Index(const int& index) const
{
    return kutEOSeqIntObj<Seq, ItemIntObj>::GetItemIntObj(index);
}

template <class Seq, class ItemIntObj>
omuPrimitive* kutEOSeqIntObj<Seq, ItemIntObj>::Slice(const int& lo, const int& hi) const
{
    // todo
    return 0;
}

template <class Seq, class ItemIntObj>
omuPrimitive* kutEOSeqIntObj<Seq, ItemIntObj>::Repeat(const int& _num) const
{
    // todo
    return 0;
}
template <class Seq, class ItemIntObj>
omuPrimitive* kutEOSeqIntObj<Seq, ItemIntObj>::Concat(omuSeqIntObj* _newSeq) const
{
    // todo
    return 0;
}

template <class Seq, class ItemIntObj>
int kutEOSeqIntObj<Seq, ItemIntObj>::Remove(const int& _index)
{
    basMdb mdb(basBasis::Instance()->Fetch());
    return 0;
}
template <class Seq, class ItemIntObj>
int kutEOSeqIntObj<Seq, ItemIntObj>::RemoveSlice(const int& _lo, const int& _hi)
{
    // todo
    return 0;
}

template <class Seq, class ItemIntObj>
const char* kutEOSeqIntObj<Seq, ItemIntObj>::TypeName() 
{
    // to do
    return "";
}

#endif
