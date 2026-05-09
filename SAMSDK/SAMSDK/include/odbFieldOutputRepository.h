/* -*- mode: c++ -*- */
#ifndef odbFieldOutputRepository_h
#define odbFieldOutputRepository_h

// Begin local includes
#include <odbFieldOutput.h>
#include <cowBtreeString2ListInt.h>

// Forward declarations

class ddbFieldFrame;
class ddbFieldStep;
COWCOW_DECL(ddbFieldFrame); 
COWCOW_DECL(ddbFieldStep); 

class odbFieldOutputRepositoryIT;

ODBCONTAINER_DECL(QString, odbFieldOutput, odbFieldMap);

class odbFieldOutputRepository 
{
    friend class odbFrame;
    friend class odbFieldOutputRepositoryIT;
public:
    int size() const;
    const odbFieldOutput& constGet(const QString& name) const;
    odbFieldOutput& get(const QString& name);
    const odbFieldOutput& operator[](const QString& name) const {return constGet(name);};
    odbFieldOutput& operator[](const QString& name) {return get(name);};
    bool isMember(const QString& name) const;
    const odbSequenceString getFieldOutputNames() const;

public: // Undocumented and unsupported
    ~odbFieldOutputRepository();
    odbFieldOutputRepository(const odbFieldOutputRepository&);
    odbFieldOutputRepository(const ddbFieldFrame& frame,
			      const ddbAssemblyCOW& assembly,
			      const ddbFieldStep& step,
			      const int frameIndex);
private:
    odbFieldOutputRepository();
    bool ReadField(const QString& name) const;

    const odbFieldMap& getFieldOutputMap() const;
    bool ReadFields();
    void InsertUnlessMember(const QString& , const odbFieldOutput&);
    void modifyLabel(QString& varLabel, const QString& desc) const;

    ddbFieldFrameCOW m_fieldFrame;
    ddbAssemblyCOW m_rootAssy;   // 16
    odbFieldMap m_map; // 32
    odbFieldOutput m_fieldOutput;  //544
    ddbFieldStepCOW m_fieldStep; //1032
    int m_frameIndex;  //1048
    bool allFieldRead; //1052
};

class odbFieldOutputRepositoryIT 
{
public:
    odbFieldOutputRepositoryIT (const odbFieldOutputRepository& );

    void first() {m_iter.first();}
    void next() {m_iter.next();}
    bool isDone() {return m_iter.isDone();}
    const QString& currentKey() {return m_iter.currentKey();}

    const odbFieldOutput& currentValue() {return m_iter.currentValue();}

private:
    odbFieldMapIT m_iter;
};

#endif // #ifndef odbFieldOutputRepository_h
