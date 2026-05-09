#ifndef hdfIMarkerLog_h
#define hdfIMarkerLog_h

#include <utlBtreeUint2Ptr.h>
#include <omiSingleton.h>
#include <hdf5.h>

class hdfIMarkerLog : public omiSingleton<hdfIMarkerLog>
{
	friend class omiSingleton<hdfIMarkerLog>;
public:
	~hdfIMarkerLog();

    void Start(const hid_t& file_id);
    void End();
    const hid_t& RootId() { return group_id; }

public:
    // use for read
    void Add(uint marker, void* ptr)
    {
        if (marker != 0)
            log_.Insert(marker, ptr);
    }

    void* LookUp(uint marker) { return log_.ConstGet(marker); }
    void Clear(void) { log_.Clear(); }

private:
    hid_t group_id;
    utlBtreeUint2Ptr     log_;
};

#endif