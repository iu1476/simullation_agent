#ifndef ddbHistoryBuffer_h
#define ddbHistoryBuffer_h

// Begin local includes
#include <resHistoryStepShortcut.h>

#include <cowBtreeStringInt.h>

#include <omiIntTableInt.h>

#include <utfResEnum.h>

struct ddbBufferEntry
{
    ddbBufferEntry();
    ~ddbBufferEntry();
    int globalClockIndex;
    int index;
    int clockIndex;
    int bufferIndex;
    int bufferCount;
};

struct ddbClockBufferEntry
{
    ddbClockBufferEntry();
    ~ddbClockBufferEntry();
    int index;
    int bufferIndex;
    int bufferCount;
};

class ddbHistoryBuffer
{
public:
    ddbHistoryBuffer();
    ~ddbHistoryBuffer();
    void SetPresize(int p) { presize = p; }
    void SetMaxSize(int ms) { maxBufferSize = ms; }
    void SetStorageType(resStorageTypeEnm str) { storageType = str; }
    void SetHistoryStep(const resHistoryStepShortcut& sc);
    void CreateEntries();
    void AppendData(int index, float data);
    void AppendData(int index, float data, float data2);
    void AppendDataBlock(int index, int size, float* data);
    void AppendData(int index, double data);
    void AppendDataBlock(int index, int size, double* data);
    void AppendTimeData(int index, float time);
    void AppendTimeDataBlock(int cIndex, int size, float* timeData);
    void FlushAll();
    void Replace();
    void FlushForClock(const int&);
    void ResetClockCount(int clockIndex);
    int GetDataCount(int clockIndex) { if (!clockData.IsMember(clockIndex)) return -1; else return clockData.ConstGet(clockIndex); }

    void Clear();

private:
    ddbBufferEntry* entries;
    ddbClockBufferEntry* clockEntries;
    omiIntTableInt entryHash;
    omiIntTableInt clockEntryHash;
    omiIntTableInt clockData;
    omiIntTableInt clockDataCount;
    float* dataFlt;
    double* dataDbl;
    float* timeData;
    int presize;
    int maxBufferSize;
    int numHistInBuffer;
    resHistoryStepShortcut histStepShortcut;
    resStorageTypeEnm storageType;
    QString databaseName;
};

#endif