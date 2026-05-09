/* -*- mode: c++ -*- */
#ifndef mesDot_h
#define mesDot_h

//
// Includes
//


// Begin local includes

#include <gslDot.h>
#include <typTypeTag.h>
#include <bmgHitRecord.h>
#include <clsxp1DArrayListUint.h>
#include <clsUid.h>

class bmeMesh;
class ftrFeatureList;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//

//
// Class definition
//

class mesDot : public gslDot
{
public:

    // Constructors, Destructor

    mesDot(const bmgHitRecord&,
        const bmeMesh&,
        const gslMatrix& xform
    );

    virtual ~mesDot();

    virtual gslDot* Copy() const;

    // Member functions

    bool Regenerate(const ftrFeatureList*);

    virtual void* CreateHitRecord(const ftrFeatureList* fl)const;
    virtual int NmrParents() const;
    virtual int GetNthParentId(int i) const;
    int GetUserNodeLabel() const { return _node_label; }

private:

    clsxp1DArrayListUint parent_ids; // 72 To store parent ids

    bool ComputePoint(const bmeMesh&, const gslMatrix&);

    int _node_label; // 120, 30
    double _regenTimestamp; // 128, 16


public:
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    mesDot* DeepCopy() const
    {
        return (mesDot*)(this->gslDot::DeepCopy());
    }

public:

    // Messaging/Database interface
    mesDot(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


#endif  // #ifdef mesDot_h