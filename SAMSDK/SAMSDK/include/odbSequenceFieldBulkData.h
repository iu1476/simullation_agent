/* -*- mode: c++ -*- */
#ifndef odbSequenceFieldBulkData_h
#define odbSequenceFieldBulkData_h

// Begin local includes
#include <ddbSet.h>
#include <odbFieldValueList.h>
#include <odbSequenceFieldValue.h>
#include <odbFieldBulkData.h>
#include <cowList.h>
// End local includes

COWLIST_DECL(odbFieldBulkDataCOW, odbFieldBulkDataList)

class odbSequenceFieldBulkData 
{

public:

    // documented and supported

    int size() const;
    const odbFieldBulkData& constGet(int index) const; 
    const odbFieldBulkData& operator[](int index) const;
    odbFieldBulkData& get(int index);

    // undocumented and unsupported

    odbSequenceFieldBulkData();
    odbSequenceFieldBulkData(const odbSequenceFieldValue& sfCon);
    void clearAll();

private:

    odbSequenceFieldValue m_fieldValueCont;
    odbFieldBulkDataList   m_bulkDataList;
};

#endif // #ifndef odbSequenceFieldBulkData_h
