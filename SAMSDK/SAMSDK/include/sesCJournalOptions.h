/* -*- mode: c++ -*- */
#ifndef sesCJournalOptions_h
#define sesCJournalOptions_h

//
// Begin Local Includes
//
#include <omiSingleton.h>
//
// Class definition
//

enum sesCGeometryJournalEnm
{
    sesC_Coordinate = 0,
    sesC_Index,
    sesC_CompressedIndex
};

//Format Options Enum
enum  sesCFormatEnm
{
    sesC_Automatic = 0,
    sesC_Engineering,
    sesC_Scientific
};

enum sesCFormatContextEnm
{
    sesC_DefaultFormat = 0,
    sesC_GeometryFormat,
    sesC_FieldReportFormat
};


class sesCJournalOptions : public omiSingleton<sesCJournalOptions>
{
    friend class omiSingleton<sesCJournalOptions>;

public:
    sesCJournalOptions();
    ~sesCJournalOptions() {};

    void SetReplayGeometry(sesCGeometryJournalEnm);
    void SetRecoverGeometry(sesCGeometryJournalEnm);

    sesCGeometryJournalEnm GetReplayGeometry();
    sesCGeometryJournalEnm GetRecoverGeometry();
private:
    sesCGeometryJournalEnm _replayGeometry;
    sesCGeometryJournalEnm _recoverGeometry;
};

#endif  // #ifdef sesCJournalOptions_h