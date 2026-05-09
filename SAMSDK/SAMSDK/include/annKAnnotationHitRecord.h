/* -*- mode: c++ -*- */
#ifndef annKAnnotationHitRecord_h
#define annKAnnotationHitRecord_h

// Begin local includes
#include <gdyHitRecord.h>
#include <annKAnnotationRef.h>
#include <QString>
#include <cowList.h>

enum annKHitDetailEnm
{
    annK_HIT_NOTHING,
    annK_HIT_WHOLE,
    annK_HIT_STARTPOINT,
    annK_HIT_ENDPOINT
};


// This class represents a hit record for a single annotation.
class annKAnnotationHitRecord : public gdyHitRecord
{
public:

    // Constructor
    annKAnnotationHitRecord(const annKAnnotationRef& ref, int detail);

    // Compare
    virtual bool IsEqual(const gdyHitRecord& other)const;

    // Access methods
    const annKAnnotationRef& Reference() const;
    int Detail() const;
    void SetDetail(int detail);

    // Utilities
    QString GetTranslateCommand(
        const QString& containerPath,
        double dx,
        double dy
    ) const;

    QString GetCopyCommand(
        const QString& containerPath,
        const QString& targetName,
        const QString& sourceContainer,
        double dx,
        double dy
    ) const;

private:
    // Translate command for an annotation reference
    QString GetTranslateCommand(
        const QString& containerPath,
        const QString& targetName,
        double dx,
        double dy
    ) const;

    annKAnnotationRef m_reference; // 32
    int m_detail; // 56, 14
};

typedef annKAnnotationHitRecord* annKAnnotationHitRecordP;
COWLIST_DECL(annKAnnotationHitRecordP, annKListAnnotationHitRecord);


#endif /* annKAnnotationHitRecord_h */