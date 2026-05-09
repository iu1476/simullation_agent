#ifndef odbSectionPoint_h
#define odbSectionPoint_h

// Begin local includes
#include <odbTypes.h>
// End local includes

class odbSectionPoint
{
public:
    int number() const { return m_number; }
    const QString description() const { return m_description; }

private:
    int        m_number; // 0
    QString m_description; // 8

public:    // undocumented and unsupported
    odbSectionPoint();
    odbSectionPoint(const int number, const QString& desc);

    bool operator==(const odbSectionPoint& rhs) const;
    bool operator!=(const odbSectionPoint& rhs) const;
};

#endif // odbSectionPoint_h