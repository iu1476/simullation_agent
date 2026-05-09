/* -*- mode: c++ -*- */
#ifndef odmBtreeString2Ptr_h
#define odmBtreeString2Ptr_h

// Begin local includes
#include <QString>
#include <omiBtree.h>

class odmString
{
public:
    odmString() : m_repr() {}
    odmString(const QString &str) : m_repr(str) {}
    QString m_repr;
};

template <class Key>
int BtreeCompare(const Key& key1, const Key& key2);

inline int BtreeCompare(const odmString &key1, const odmString &key2)
{
    int l1 = key1.m_repr.size();
    int l2 = key2.m_repr.size();

    if ( l1 == l2 )
        return QString::compare(key2.m_repr, key1.m_repr);
    else if ( l1 < l2 )
    {
        int rr = QString::compare(key2.m_repr.left(l1 - 3), key1.m_repr.left(l1 - 3));
        return (rr == 0 ? 1 : rr);
    }
    else
    {
        int rr = QString::compare(key2.m_repr.left(l2 - 3), key1.m_repr.left(l2 - 3));
        return (rr == 0 ? -1 : rr);
    }
}

typedef void* Ptr;

OMIBTREE_DECL(odmString, Ptr, odmBtreeString2Ptr);

#endif
