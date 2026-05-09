// -*- Mode: C++ -*-
#ifndef annCMapString2AnnotationCow_h
#define annCMapString2AnnotationCow_h

// Begin local includes
#include <annCListPairStringAnnotation.h>
#include <cowMap.h>
#include <cowArrayCOW.h>

// Forward declarations

class annCMapString2AnnotationCowImplIter;
class annCMapString2AnnotationCowIter;

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

typedef annCListPairStringAnnotation::Node *annCListPairStringAnnotationNodeP;
COWMAP_DECL(QString, annCListPairStringAnnotationNodeP, annCMapString2ListNodeP);
COWMAP_DECL(int, annCListPairStringAnnotationNodeP, annCMapInt2ListNodeP);

class annCMapString2AnnotationCowImpl
{
    friend class annCMapString2AnnotationCowImplIter;
public:
    typedef QString Key;
    typedef annCAnnotationCOW Value;

    annCMapString2AnnotationCowImpl();
    annCMapString2AnnotationCowImpl( const annCMapString2AnnotationCowImpl & );
    void operator = ( const annCMapString2AnnotationCowImpl & );

    void Remove( const Key &key );
    void PushFront( const Key &key, const Value &value );
    void PushBack( const Key &key, const Value &value );
    void InsertBefore( const Key &key, const Value &value, const Key &other );
    void InsertAfter( const Key &key, const Value &value, const Key &other );
    void ChangeKey( const Key &from, const Key &to );

    const Key &GetFirst() const;
    const Key &GetLast() const;
    const Key &GetNext( const Key &key ) const;
    const Key &GetPrevious( const Key &key ) const;
    
    void MoveBefore( const Key &key, const Key &other );
    void MoveAfter( const Key &key, const Key &other );

    const Value &ConstGet( const Key &key ) const;
    Value &Get( const Key &key );

    const Value &ConstGet( unsigned id ) const;
    Value &Get( unsigned id );

    bool IsMember( const Key &key ) const;
    bool IsMember( unsigned id ) const;

    unsigned GetId( const Key &key ) const;
    const Key &GetKey( unsigned id ) const;

    int Size() const { return m_map.Size(); }
    bool IsEmpty() const { return m_map.IsEmpty(); }
    void Clear();

private:
    typedef annCPairStringAnnotation Pair; 

    annCListPairStringAnnotation m_list; // 0
    annCMapString2ListNodeP      m_map; // 24
    annCMapInt2ListNodeP         m_idMap; // 48
};

COWARRAYCOW2_DECL(annCMapString2AnnotationCowImpl, cowDirect);

class annCMapString2AnnotationCowImplIter
{
public:
    typedef annCMapString2AnnotationCowImpl::Key Key;
    typedef annCMapString2AnnotationCowImpl::Value Value;

    annCMapString2AnnotationCowImplIter( const annCMapString2AnnotationCowImpl &m )
        : m_list(m.m_list), m_currentNode(NULL) {}

    void First() { m_currentNode = m_list.GetFirst(); }
    void Last() { m_currentNode = m_list.GetLast(); }
    void Next() { m_currentNode = m_list.GetNext( m_currentNode ); }
    void Previous() { m_currentNode = m_list.GetPrevious( m_currentNode ); }
    bool IsDone() { return !m_currentNode; }

    const Key &CurrentKey() const { return m_list.ConstGet( m_currentNode ).key; }
    unsigned CurrentId() const { return m_list.NodeId( m_currentNode ); }
    const Value &CurrentValue() const { return m_list.ConstGet( m_currentNode ).value; }

private:
    const annCListPairStringAnnotation &m_list;
    annCListPairStringAnnotation::Node *m_currentNode;
};


////////////////////////////////////////////////////////////////////////////////
//
// This class is an equivalent of cow_Map<Key,Value>, except that
// the order of keys can be freely rearranged by the client.
//
class annCMapString2AnnotationCow
{
    friend class annCMapString2AnnotationCowIter;
public:
    typedef QString Key;
    typedef annCAnnotationCOW Value;

    annCMapString2AnnotationCow() : m_map( new annCMapString2AnnotationCowImpl ) {}

    void Remove( const Key &key ) { m_map.Get().Remove( key ); }
    void PushFront( const Key &key, const Value &value ) { m_map.Get().PushFront( key, value ); }
    void PushBack( const Key &key, const Value &value ) { m_map.Get().PushBack( key, value ); }
    void InsertBefore( const Key &key, const Value &value, const Key &other ) {
        m_map.Get().InsertBefore( key, value, other ); }
    void InsertAfter( const Key &key, const Value &value, const Key &other ) { 
        m_map.Get().InsertAfter( key, value, other ); }
    void ChangeKey( const Key &from, const Key &to ) { m_map.Get().ChangeKey( from, to ); }

    const Key &GetFirst() const { return m_map.ConstGet().GetFirst(); }
    const Key &GetLast() const { return m_map.ConstGet().GetLast(); }

    // Note: These will wrap around
    const Key &GetNext( const Key &key ) const { return m_map.ConstGet().GetNext(key); }
    const Key &GetPrevious( const Key &key ) const { return m_map.ConstGet().GetPrevious(key); }

    void MoveBefore( const Key &key, const Key &other ) { m_map.Get().MoveBefore( key, other ); }
    void MoveAfter( const Key &key, const Key &other ) { m_map.Get().MoveAfter( key, other ); }

    const Value &ConstGet( const Key &key ) const { return m_map.ConstGet().ConstGet(key); }
    Value &Get( const Key &key ) { return m_map.Get().Get(key); }

    const Value &ConstGet( unsigned id ) const { return m_map.ConstGet().ConstGet(id); }
    Value &Get( unsigned id ) { return m_map.Get().Get(id); }

    bool IsMember( const Key &key ) const { return m_map.ConstGet().IsMember(key); }
    bool IsMember( unsigned id ) const { return m_map.ConstGet().IsMember(id); }

    unsigned GetId( const Key &key ) const { return m_map.ConstGet().GetId(key); }
    const Key &GetKey( unsigned id ) const { return m_map.ConstGet().GetKey(id); }

    int Size() const { return m_map.ConstGet().Size(); }
    bool IsEmpty() const { return m_map.ConstGet().IsEmpty(); }
    void Clear() { m_map.Get().Clear(); }

private:
    annCMapString2AnnotationCowImplCOW m_map;

public:
    annCMapString2AnnotationCow(const clsReadVisitor& rv );
    void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
};

// Iterator class for the map.
// Note: Iterator access is faster than using map member functions for iteration!
class annCMapString2AnnotationCowIter
    : public annCMapString2AnnotationCowImplIter
{
public:
    annCMapString2AnnotationCowIter( const annCMapString2AnnotationCow &m )
        : annCMapString2AnnotationCowImplIter( m.m_map.ConstGet() ) {}
};


#endif
