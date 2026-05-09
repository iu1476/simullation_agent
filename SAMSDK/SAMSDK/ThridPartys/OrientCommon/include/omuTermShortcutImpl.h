/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omu_TermShortcutImpl.h
// 
// Description:
//    
// Simple impl shortcut for path and name only.
// These do not implement Get, ConstGet
// This is a Terminal shortcut (i.e no parent)
//


#ifndef omuTermShortcutImpl_h
#define omuTermShortcutImpl_h

//
// Begin Local Includes
//
#include <omuShortcut.h>


class omuTermShortcutImpl: public omuShortcutImpl
{
  public:

    virtual ~omuTermShortcutImpl() {}

    omuTermShortcutImpl(const QString &_fullRepr,
                         bool inMdb=false, bool inOdb=false,
                         bool inSession=false)
        : name(_fullRepr),
          m_inMdb(inMdb),
          m_inOdb(inOdb),
          m_inSession(inSession) {}

    virtual omuShortcutImpl* Copy() const
        {  return new omuTermShortcutImpl(*this); }

    virtual QString Name() const { return name; }
    virtual QString Path() const { return name; }

    virtual bool InModel() const { return m_inMdb; }
    virtual bool InOdb() const { return m_inOdb; }
    virtual bool InSession() const { return m_inSession; }

private:
    QString name;
    bool m_inMdb;
    bool m_inSession;
    bool m_inOdb;
};

#endif  // #ifdef omu_TermShortcutImpl_h
