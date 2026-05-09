// -*- Mode: C++ -*-
#ifndef romWriteRecord_h
#define romWriteRecord_h
// Begin local includes

// Forward declarations
class romTransporter;
class romHistoryEntry;

class romWriteRecord
{
public:
    romWriteRecord(romTransporter* transporter);
    ~romWriteRecord();

    // If not already present, inserts the uid into the set of
    // written uids and returns true. If uid already exists in
    // this set, returns false.
    bool Record(romHistoryEntry* entry);

private:
    romTransporter* m_Transporter; // 0
    romWriteRecord* m_Previous; // 8, 1
};

#endif