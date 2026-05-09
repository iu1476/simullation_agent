/* -*- mode: c++ -*- */

#ifndef kseKBeamOrientationContainerIntObj_h
#define kseKBeamOrientationContainerIntObj_h

// Begin local includes
#include <omuSeqIntObj.h>
#include <ptoCPartAttributeList.h>
#include <kseKPartAttributeListShortcut.h>
#include <ftrPrimaryObjShortcut.h>

class kseKBeamOrientationContainerIntObj : public omuSeqIntObj
{
public:
    kseKBeamOrientationContainerIntObj(const kseKPartAttributeListShortcut&, const ftrPrimaryObjShortcut&);
    virtual omuPrimitive* Copy() const;

    virtual int Length() const; // skips reinforcements

    virtual omuPrimitive* Index(const int&) const; // skips reinforcements
    virtual omuPrimitive* Slice(const int& _lo, const int& _hi) const;
    virtual omuPrimitive* Repeat(const int& _num) const;
    virtual omuPrimitive* Concat(omuSeqIntObj* _newSeq) const;
    virtual int Remove(const int& _index); // skips reinforcements
    virtual int RemoveSlice(const int& _lo, const int& _hi);
    //    int RemoveOrientationSlice(const int& _lo, const int& _hi,cow_String modelName);

    virtual omuPrimitive* Summary() const;
    static const char* TypeName();

    const omuShortcut& BaseShortcut() const { return shortcut; }

protected:
    kseKPartAttributeListShortcut shortcut;
    ftrPrimaryObjShortcut primaryObjectShortcut;
};

#endif  // #ifdef kseKBeamOrientationContainerIntObj_h