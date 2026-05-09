/*   -*- mode: c++ -*-   */

#ifndef odiCCategorySpec_h
#define odiCCategorySpec_h

// Begin local includes
#include <QString>

// Forward Declaration
class omuPrimTuple;
class odiCVariableSelection;

class odiCCategorySpec
{
public:
    odiCCategorySpec(int catId)
        :   m_catId(catId),
            m_catLabel(),
            m_diffLocations(false),
            m_topId(-1),
            m_bottomId(-1),
            m_topLabel(),
            m_bottomLabel()
    {}

    odiCCategorySpec(int catId,
        const QString& catLbl,
        bool diffLoc,
        int topId,
        int botId,
        const QString& topLbl,
        const QString& botLbl
    )
        :   m_catId(catId),
            m_catLabel(catLbl),
            m_diffLocations(diffLoc),
            m_topId(topId),
            m_bottomId(botId),
            m_topLabel(topLbl),
            m_bottomLabel(botLbl)
    {}

    odiCCategorySpec(const odiCCategorySpec& copy)
        :   m_catId(copy.m_catId),
            m_catLabel(copy.m_catLabel),
            m_diffLocations(copy.m_diffLocations),
            m_topId(copy.m_topId),
            m_bottomId(copy.m_bottomId),
            m_topLabel(copy.m_topLabel),
            m_bottomLabel(copy.m_bottomLabel)
    {}

    ~odiCCategorySpec() {}

    odiCCategorySpec& operator=(const odiCCategorySpec&);
    bool operator==(const odiCCategorySpec& rhs) const;
    bool operator!=(const odiCCategorySpec& rhs) const;
    int operator-(const odiCCategorySpec& rhs) const;

    int categoryId() const { return m_catId; }
    const QString& categoryLabel() const { return m_catLabel; }
    bool showDiffLocations() const { return m_diffLocations; }
    int topId() const { return m_topId; }
    int bottomId() const { return m_bottomId; }
    const QString& topLabel() const { return m_topLabel; }
    const QString& bottomLabel() const { return m_bottomLabel; }

    bool isEmpty() const { return m_catLabel.isEmpty(); }

    void reset(
        int catId,
        const QString& catLbl,
        bool diffLoc,
        int topId,
        int botId,
        const QString& topLbl,
        const QString& botLbl
    );

    void PackTuple(omuPrimTuple&) const;

    static void UnpackTuple(
        omuPrimTuple& tup, 
        int numEnt,
        odiCCategorySpec**& catSpec
    );

    void Print(QString&) const;

private:
    odiCCategorySpec();

    int m_catId; // 0
    QString m_catLabel; // 8, 1; 16, 2
    bool m_diffLocations; // 24
    int m_topId; // 28, 7
    int m_bottomId; // 32, 8
    QString m_topLabel; // 40, 5; 48, 6
    QString m_bottomLabel; // 56, 7; 64, 8
};

#endif