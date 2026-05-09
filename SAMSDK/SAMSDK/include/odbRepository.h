/* -*- mode: c++ -*- */
#ifndef odbRepository_h
#define odbRepository_h

// Begin local includes
#include <cowBtree.h>
// End local includes
// Forward Declarations
template <class KEY, class VALUE>
class odbRepositoryIterator;

template <class Key, class Value>
class odbRepository;


template <class KEY, class VALUE>
class odbRepository : private cowBtree<KEY, VALUE>
{
public:
    inline VALUE& operator[](const KEY& name) { CheckKey(name); return Get(name); }
    inline int  size() const { return cowBtree<KEY, VALUE>::Size(); }
    inline VALUE& get(const KEY& name) { CheckKey(name); return Get(name); }
    inline const VALUE& constGet(const KEY& name) const { CheckKey(name); return ConstGet(name); }
    inline bool isMember(const KEY& name) const { return IsMember(name); };
    inline bool isEmpty() const { return cowBtree<KEY, VALUE>::IsEmpty(); };
    inline void insertUnlessMember(const KEY& name, const VALUE& step) { cowBtree<KEY, VALUE>::InsertUnlessMember(name, step); };
    inline void yank(const KEY& name) { CheckKey(name); cowBtree<KEY, VALUE>::Remove(name); }
private:
    friend class odbRepositoryIterator<KEY, VALUE>;
    bool CheckKey(const KEY& name) const;

};

template <class KEY, class VALUE>
class odbRepositoryIterator : private cowBtreeIterator<KEY, VALUE>
{
public:
    odbRepositoryIterator(const odbRepository<KEY, VALUE>& container)
        : cowBtreeIterator<KEY, VALUE>(container) {}

    void first() { cowBtreeIterator<KEY, VALUE>::First(); }

    void next() { cowBtreeIterator<KEY, VALUE>::Next(); }

    const VALUE& currentValue() { return cowBtreeIterator<KEY, VALUE>::CurrentValue(); }

    const KEY& currentKey() { return cowBtreeIterator<KEY, VALUE>::CurrentKey(); }

    bool isDone() const { return cowBtreeIterator<KEY, VALUE>::IsDone(); }

};

#define ODBCONTAINER_IMPL( KEY, VALUE, NAME) \
COWBTREE_IMPL(KEY,VALUE,NAME ## BT); \
template class odbRepository<KEY,VALUE>; \
template class odbRepositoryIterator<KEY,VALUE>;

#define ODBCONTAINER_DECL( KEY, VALUE, NAME) \
COWBTREE_DECL(KEY,VALUE,NAME ## BT); \
typedef odbRepository<KEY,VALUE> NAME; \
typedef odbRepositoryIterator<KEY,VALUE> NAME  ## IT;

#define ODBNEWCONTAINER_IMPL( KEY, VALUE, NAME) \
COWBTREE_IMPL(KEY,VALUE,NAME ## BT); \
template class odbRepository<KEY,VALUE>; \
template class odbRepositoryIterator<KEY,VALUE>;

#define ODBNEWCONTAINER_DECL( KEY, VALUE, NAME) \
COWBTREE_DECL(KEY,VALUE,NAME ## BT); \
typedef odbRepository<KEY,VALUE> NAME ## IMPL; \
typedef odbRepositoryIterator<KEY,VALUE> NAME  ## IT; 

#endif // #ifndef odbRepository_h