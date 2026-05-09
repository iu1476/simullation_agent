#ifndef ddbHistory_h
#define ddbHistory_h

// Begin local includes
#include <resHistoryShortcut.h>
#include <resHistory.h>
#include <utfResEnum.h>

#include <ddbElementClass.h>
#include <ddbPartInstance.h>
#include <ddbHistoryClock.h>
#include <ddbSet.h>
#include <ddbAssembly.h>

// Forward declarations
class ddbHistoryFloat;
class ddbHistoryDouble;

class ddbHistory
{
public:
    ddbHistory(const resHistoryShortcut& shortcut);
    ddbHistory(resHistory* hist);
    ddbHistory(const resHistory& hist);

    ddbHistory(const resHistoryCOW& hist);

    ddbHistory();

    QString variableLabel() const;
    QString variableDescription() const;

    resOutputPositionEnm type() const;
    resStorageTypeEnm storageType() const;

    const ddbHistoryClock clock() const;
    int locationIndex() const;
    ddbPartInstance partInstance() const;
    ddbAssembly assembly() const;
    int elementNumber() const;
    int integrationPoint() const;
    ddbSet set() const;
    int nodeNumber() const;
    ddbElementClass elementClass() const;
    int faceId() const;
    int tracerNumber() const;
    ddbElementClass aleElementClass() const;

    const QString& name() const;
    const QString& loadCaseName() const;
    const QString& filterName() const;
    resPairEnm isPair() const;
    void setName(const QString& nm);
    void setPair(resPairEnm p);
    void setFilterName(const QString& filter);
    void setIndex(int i) { index = i; }
    void setLoadCaseName(const QString& loadCaseName);
    int getIndex() const { return index; }

    bool hasLoadCase() const;
    bool hasFilter() const;
    resHistoryShortcut Shortcut() const { return shortcut; }
    resHistoryCOW Object() const { return history; }

    // Casting operators
    operator ddbHistoryFloat() const;
    operator ddbHistoryDouble() const;

protected:
    bool persistent;
    int index;
    resHistoryShortcut shortcut;
    resHistoryCOW history;
};

#endif