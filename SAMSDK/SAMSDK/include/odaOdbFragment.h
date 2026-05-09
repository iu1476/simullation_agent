#ifndef odaOdbFragment_h
#define odaOdbFragment_h

// Begin local includes
#include <omuFragment.h>
#include <ddrDdbShortcut.h>
#include <odaOdbIntObj.h>

class odaOdbFragment : public omuFragment<odaOdbIntObj>
{
public:
    virtual ~odaOdbFragment();

    void SetOdbPath(const QString& _path) { path = _path; }
    void SetOdbName(const QString& _name) { odbName = _name; }
    void SetOdbShortcut(const ddrDdbShortcut& sc) { odbShortcut = sc; }
    const QString& OdbName() const { return odbName; }

protected:
    QString path;
    QString odbName;
    ddrDdbShortcut odbShortcut;
};

#endif