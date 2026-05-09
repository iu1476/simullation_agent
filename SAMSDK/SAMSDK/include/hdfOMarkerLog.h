#ifndef hdfOMarkerLog_h
#define hdfOMarkerLog_h

#include <utlBtreePtr2Uint.h>
#include <clsIntCOW.h>
#include <omiSingleton.h>
#include <hdf5.h>

class hdfOMarkerLog : public omiSingleton<hdfOMarkerLog>
{
	friend class omiSingleton<hdfOMarkerLog>;
private:
    hdfOMarkerLog();

public:
	~hdfOMarkerLog();

public:
    void Start(const hid_t& file_id);
    void End();

    const hid_t& RootId() { return group_id; }

public:
    bool IsPresent(const clsIntCOW& cow, uint& marker);
    bool IsPresent(const void* ptr, uint& marker);

    uint Add(const clsIntCOW& cow);
    uint Add(const void* ptr);

    void Clear();

private:
    utlBtreePtr2Uint log_;
    uint nextmarker_;
    hid_t group_id;
    
};

#endif