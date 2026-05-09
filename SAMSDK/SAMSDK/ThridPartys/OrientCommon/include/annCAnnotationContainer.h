// -*- Mode: C++ -*-
#ifndef annCAnnotationContainer_h
#define annCAnnotationContainer_h

// Begin local includes
#include <mdlRepository.h>
#include <annCMapString2AnnotationCow.h>
#include <cowListString.h>

#include <clsUid.h>

//
// Forward declarations
//
class annCAnnotationContainerIT;
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;


//
// Class definition
//
class annCAnnotationContainer : public mdlRepository
{
    friend class annCAnnotationContainerIT;
public:
    annCAnnotationContainer();
    virtual ~annCAnnotationContainer();

    virtual mdlExtension* Copy() const;

    // Interface
    bool Remove(const QString& name);
    void Insert(const QString& name, const annCAnnotation& ann);
    void Insert(const QString& name, annCAnnotation* ann); // adopt insert method
    bool ChangeKey(const QString& fromName, const QString& toName);
    void Clear();

    bool BringToFront(const QString& name);
    bool SendToBack(const QString& name);
    bool BringForward(const QString& name);
    bool SendBackward(const QString& name);

    const QString& GetFirst() const { return m_map.GetFirst(); }
    const QString& GetLast() const { return m_map.GetLast(); }
    const QString& GetNext(const QString& key) const { return m_map.GetNext(key); }
    const QString& GetPrevious(const QString& key) const { return m_map.GetPrevious(key); }

    bool MoveBefore(const QString& key, const QString& other);
    bool MoveAfter(const QString& key, const QString& other);

    unsigned GetId(const QString& name) const { return m_map.GetId(name); }
    QString GetName(unsigned id) const { return m_map.GetKey(id); }

    bool IsMember(const QString& name) const { return m_map.IsMember(name); }
    bool IsMember(unsigned id) const { return m_map.IsMember(id); }

    bool IsEmpty() const { return m_map.Size() == 0; }
    int Size() const { return m_map.Size(); }

    annCAnnotation& Get(const QString& name);
    const annCAnnotation& ConstGet(const QString& name) const;

    annCAnnotation& Get(unsigned id);
    const annCAnnotation& ConstGet(unsigned id) const;

    cowListString Keys() const;

    const annCMapString2AnnotationCow& ConstGetMap() const { return m_map; }

public:  // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:  // DDB interface

    // As a collection
    annCAnnotationContainer(const clsReadVisitor& rv, bool asCollection);
    void DBWrite(const clsWriteVisitor& wv, bool asCollection) const;
    // As an object containing a collection
    annCAnnotationContainer(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;

    static void InitializeMetadata(clsClassRegistrar& reg);
    void NewUid();

private:

    void PostDeltaRename(const QString& fromName, const QString& toName) const;
    void PostDeltaInsert(const QString& name) const;
    void PostDeltaRemove(const QString& name);
    void PostDeltaMove(const QString& name, int index);

    int IndexOf(const QString& name) const;

    clsUid m_ClsUid;
    annCMapString2AnnotationCow m_map;
};

class annCAnnotationContainerIT
    : public annCMapString2AnnotationCowIter
{
public:
    annCAnnotationContainerIT(const annCAnnotationContainer& c)
        : annCMapString2AnnotationCowIter(c.m_map) {}

    const annCAnnotation& CurrentValue() const
    {
        return annCMapString2AnnotationCowIter::CurrentValue().ConstGet();
    }
};

#endif