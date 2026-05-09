/* -*- mode: c++ -*- */
#ifndef ftrPersId_h
#define ftrPersId_h

//
// Includes
//
#include <assert.h>
#include <stddef.h>


// Begin local includes
#include <cowList.h>
#include <HashTable.h>

//
// Constants
//

class ftrPersId
{
public:
    uint _pers_id;
    uint _feature_id;
    uint _body_id;
public:
 //    ftr_PersId(caxPersId in)
// 	{_pers_id = in.pers_id;_feature_id = in.feature_id;}
    ftrPersId(int pers_id, int feature_id, int body_id)
	{_pers_id = pers_id;_feature_id = feature_id; _body_id = body_id;}
    ftrPersId()
	{_pers_id = _feature_id = _body_id = 0;}
    bool operator==( const ftrPersId& in2) const
	{
	    return ((_pers_id == in2._pers_id) &&
		        (_feature_id == in2._feature_id) &&
                (_body_id == in2._body_id));
	}
    bool operator !=(const ftrPersId & in2) const
	{
	    if((_pers_id != in2._pers_id) ||
           (_feature_id != in2._feature_id) ||
           (_body_id != in2._body_id))
            return true;
	    else
            return false;
	}
};

COWLIST_ITER_DECL(ftrPersId, ftrPersIdArray);
typedef HashTable<ftrPersId, ftrPersIdArray> ftrPersIdMap;
typedef HashIterator<ftrPersId, ftrPersIdArray> ftrPersIdMapIter;
typedef HashTable<ftrPersId, uint> ftrPersIdToIntMap;


#endif  // #ifdef ftr_PersId_h



