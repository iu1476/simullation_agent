/* -*- mode: c++ -*- */
#ifndef visKSpectrum_h
#define visKSpectrum_h

//
// Begin local includes
//
#include <BasicConstants.h>
#include <cowListString.h>
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <visCEnums.h> 

//
// Section: Forward declarations
//
class omuPrimitive;
class g3dColor;

class visKSpectrum
{
public:
    visKSpectrum();
    visKSpectrum(const QString& name);
    virtual ~visKSpectrum();

    const QString& Name() const { return name; }
    virtual visCContourSpectrumEnm Type() const = 0;
    virtual int NumUserColors() const = 0;
    virtual int NumGenuineColors() const = 0;
    virtual const cowListString& GetUserColors() const = 0;
    virtual void GetOutputColors(int, cowListString&, float alpha = 1.0) const = 0;
    virtual void GetOutputColors(int, g3dColor*, float alpha = 1.0) const = 0;

    void SetName(const QString& na) { name = na; }
    virtual void SetUserColors(const cowListString& co) = 0;

    virtual visKSpectrum* Copy() const = 0;

    // needed for dynamic casting and repository
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

protected:
    QString name; // 8, 1; 16, 2
};

COWARRAYCOW2_DECL(visKSpectrum, cowVirtual);

class visKUserSpectrum : public visKSpectrum
{
public:
    visKUserSpectrum();
    visKUserSpectrum(const QString& name, const cowListString& colors);

    virtual visCContourSpectrumEnm Type() const;
    virtual const cowListString& GetUserColors() const;
    virtual int NumUserColors() const;
    virtual int NumGenuineColors() const;
    virtual void GetOutputColors(int, cowListString&, float alpha = 1.0) const;
    virtual void GetOutputColors(int, g3dColor*, float alpha = 1.0) const;

    virtual void SetUserColors(const cowListString& co);

    virtual visKSpectrum* Copy() const;

    // needed for dynamic casting and repository
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

protected:
    cowListString   userColors;
};

class visKBuiltInSpectrum : public visKSpectrum
{
public:
    visKBuiltInSpectrum();
    visKBuiltInSpectrum(visCContourSpectrumEnm);

    virtual visCContourSpectrumEnm Type() const;
    virtual const cowListString& GetUserColors() const;
    virtual int NumUserColors() const;
    virtual int NumGenuineColors() const;
    virtual void GetOutputColors(int, cowListString&, float alpha = 1.0) const;
    virtual void GetOutputColors(int, g3dColor*, float alpha = 1.0) const;

    virtual void SetUserColors(const cowListString&);

    virtual visKSpectrum* Copy() const;

    // needed for dynamic casting and repository
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

protected:
    visCContourSpectrumEnm type; // 24, 6
    cowListString emptyJunk; // 32
};


#endif