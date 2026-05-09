/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ptsK_PartReposIntObj.h
// 
// Purpose:
//
//     An Interface Object for the part repository.

#ifndef ptsKPartReposIntObj_h
#define ptsKPartReposIntObj_h

//Begin Local Includes
#include <omuDictIntObjInst.h>
#include <ptoKPartRepository.h>
#include <ptoKPartShortcut.h>

class ptsKPartReposIntObj : public omuDictIntObjStrABC
{

public:
    ptsKPartReposIntObj(const ptoKPartReposShortcut& shortcut, const QString&)
        : modelSC(shortcut.ModelShortcut()), repositoryShortcut(shortcut) {}

    virtual ~ptsKPartReposIntObj();

    virtual omuPrimitive* Copy() const;

    //
    // virtual interface to support the python-like interface to
    // our mapping objects
    //
    virtual int Length() const;	// Get the length of the map
    virtual omuPrimitive* Summary() const;

    virtual omuPrimitive* Subscript(const QString& key) const;

    virtual int Assign(const QString& key, omuPrimitive* value);

    virtual int Remove(const QString& key);

    //virtual omuPrimitive *Values() const ; 
    virtual cowList<QString> Keys() const;
    //virtual omuPrimitive *Items() const ;
    virtual omuPrimitive* ChangeKey(
        const QString& oldKey,
        const QString& newKey);
    virtual bool HasKey(const QString& key) const;

    virtual bool ProcessDeltaQuery() const;

    virtual omuPrimitive* SummaryRow(const QString& key, int&) const;

    virtual const omuShortcut& BaseShortcut() const
    {
        return repositoryShortcut;
    }

private:
    ptoKPartReposShortcut repositoryShortcut;
    basNewModelShortcut modelSC;
};

#endif
