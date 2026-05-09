#ifndef cowBtreeCompare_h
#define cowBtreeCompare_h

// Begin local includes
#include <QString>
#include <cowListString.h>
// Forward declarations

template <class Key>
int BtreeCompare(const Key& key1, const Key& key2);


inline int BtreeCompare(const int& key1, const int& key2)
{
     return key2 - key1;
}

inline int BtreeCompare(void* const& key1, void* const& key2)
{
    if (key1 < key2)
        return 1;
    if (key1 > key2)
        return -1;
    return 0;
}

inline int BtreeCompare(const qint64& key1, const qint64& key2)
{
     if(key1 < key2)
        return 1;
     if(key1 > key2)
        return -1;
     return 0;
}

inline int BtreeCompare(const size_t& key1, const size_t& key2)
{
    if (key1 < key2)
        return 1;
    if (key1 > key2)
        return -1;
    return 0;
}

inline int BtreeCompare(const QString& key1, const QString& key2)
{
    return QString::compare(key1, key2);
}

inline int BtreeCompare(const cowListString& key1, const cowListString& key2)
{
    QString str1;
    cowListStringIT iter1(key1);
    iter1.First();
    while (iter1.NotDone())
    {
        str1.append(iter1.CurrentItem());
        str1.append(".");
        iter1.Next();
    }

    QString str2;
    cowListStringIT iter2(key2);
    iter2.First();
    while (iter2.NotDone())
    {
        str2.append(iter2.CurrentItem());
        str2.append(".");
        iter2.Next();
    }
    return QString::compare(str1, str2);
}

inline int BtreeCompare(const uint& key1, const uint& key2)
{
     return key2 - key1;
}

inline int BtreeCompare(const float& key1, const float& key2)
{
     if(key1 < key2)
        return 1;
     if(key1 > key2)
        return -1;
     return 0;
}

#endif
