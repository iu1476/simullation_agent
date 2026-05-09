/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// This file contains the definition of the kutEOSeqIntObj class template.
// This implements a omuSeqIntObj derivative which communicates with
// a sequence represented with a cow_List.
//

#ifndef kutEOSeqIntObj_h
#define kutEOSeqIntObj_h

// Begin local includes
#include <omuSeqIntObj.h>
#include <basShortcut.h>


// the first arg is the sequence;
// the second arg is the interface obj to the item - this is provided
// by the macro since most interface objs are ItemIntObj.

template <class Seq, class ItemIntObj>
class kutEOSeqIntObj : public omuSeqIntObj
{
  public:

    kutEOSeqIntObj(const basShortcut<Seq>&);
    virtual omuPrimitive* Copy() const;

    virtual int Length() const;
    virtual omuPrimitive* Index(const int&) const;
    virtual omuPrimitive* Slice(const int& _lo, const int& _hi) const;
    virtual omuPrimitive* Repeat(const int& _num ) const;
    virtual omuPrimitive* Concat(omuSeqIntObj* _newSeq) const;
    virtual int Remove(const int& _index );
    virtual int RemoveSlice(const int& _lo, const int& _hi);

    // Get individual item in sequence - no template version, must be provided
    omuPrimitive* GetItemIntObj(int) const;
    
    static const char* TypeName();

    const omuShortcut& BaseShortcut() const { return m_shortcut; }

  protected:

    basShortcut<Seq> m_shortcut;
};

// Example usage:
//
// KUT_EOSEQINTOBJ_DECL(kseC_Layer, kseC_ArrayLayer, 
//                      kseK_LayerIntObj, kseK_ArrayLayerIntObj);
//
// Note: the resulting instantiation will be named Seq ## IntObj;
//       for example, the resulting name above is kseC_ArrayLayerIntObj
//
#define KUT_EOSEQINTOBJ_DECL(Seq, ItemIntObj, SeqIntObj)\
basSHORTCUT_DECL(Seq, Seq ## Shortcut);\
typedef kutEOSeqIntObj<Seq, ItemIntObj> SeqIntObj;

#define KUT_EOSEQINTOBJ_IMPL(Seq, ItemIntObj, SeqIntObj)\
basSHORTCUT_IMPL(Seq, Seq ## Shortcut);\
template class kutEOSeqIntObj<Seq, ItemIntObj>;


#endif  // #ifdef kutEOSeqIntObj_h
