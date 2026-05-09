/* -*- mode: c++ -*- */
#ifndef cowIntTable_h
#define cowIntTable_h

// Includes

// Begin local includes
#include <cowCOW.h>
#include <omiIntTable.h>

template <class ITEM>
class cowIntTableIterator;

template <class ITEM>
class cowIntTable
{
	friend class cowIntTableIterator<ITEM>;

public:
	inline cowIntTable() : tbl(new omiIntTable<ITEM>) {};

	inline bool Remove(const int& key) { return tbl.Get().Remove(key); };
	inline bool Insert(const int& key, const ITEM& value) { return tbl.Get().Insert(key, value); };
	inline const ITEM& ConstGet(const int& key) const { return tbl.ConstGet().ConstGet(key); };
	inline ITEM& Get(const int& key) { return tbl.Get().Get(key); };
	inline bool IsMember(const int& key) const { return tbl.ConstGet().IsMember(key); };
	inline int Size() const { return tbl.ConstGet().Size(); };
	inline bool IsEmpty() const { return tbl.ConstGet().IsEmpty(); };
	inline void Clear() { tbl.Get().Clear(); };

private:
	cowCOW<omiIntTable<ITEM>, cowDirect<omiIntTable<ITEM> > > tbl;
};

template <class ITEM>
class cowIntTableIterator
{
public:
	inline cowIntTableIterator(const cowIntTable<ITEM>& t) : iter(t.tbl.ConstGet()) {};

	inline void First() { iter.First(); };
	inline void Last() { iter.Last(); };
	inline void Next() { iter.Next(); };
	inline bool IsDone() const { return iter.IsDone(); };
	inline const ITEM& CurrentValue() const { return iter.CurrentValue(); };
	inline int CurrentKey() const { return iter.CurrentKey(); };

private:
	omiIntTableIterator<ITEM> iter;
};

#define COWINTTABLE_DECL(ITEM,NAME) \
typedef cowIntTable<ITEM> NAME; \
OMIINTTABLE_DECL(ITEM, NAME ## OMI); \
COWCOW_DECL(NAME ## OMI);

#define COWINTTABLE_ITER_DECL(ITEM,NAME) \
COWINTTABLE_DECL(ITEM,NAME); \
typedef cowIntTableIterator<ITEM> NAME ## IT;

#define COWINTTABLE_SORTED_ITER_DECL(ITEM,NAME) \
COWINTTABLE_ITER_DECL(ITEM,NAME); \
typedef NAME ## IT NAME ## SIT;

#define COWINTTABLE_IMPL(ITEM,NAME) \
template class cowIntTable<ITEM>; \
OMIINTTABLE_IMPL(ITEM, NAME ## OMI); \
COWCOW_IMPL(NAME ## OMI);

#define COWINTTABLE_ITER_IMPL(ITEM,NAME) \
COWINTTABLE_IMPL(ITEM,NAME); \
template class cowIntTableIterator<ITEM>;

#define COWINTTABLE_SORTED_ITER_IMPL(ITEM,NAME) COWINTTABLE_ITER_IMPL(ITEM,NAME)

#endif  // #ifdef cow_IntTable_h