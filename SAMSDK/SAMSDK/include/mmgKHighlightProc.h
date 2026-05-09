/* -*- mode: c++ -*- */
#ifndef mmgKHighlightProc_h
#define mmgKHighlightProc_h

// Begin Local Includes
#include <modCProcedure.h>
#include <mmgKHighlighter.h>
#include <omiSingleton.h>

//
// Class definition
//
class mmgKHighlightProc : public modCProcedure
{
public:

    static void RegisterHighlighter(
        const QString& pattern,
        mmgKHighlighter*
    );

    static void UnregisterHighlighter(
        const QString& pattern
    );

    static bool IsActive();

public:
    mmgKHighlightProc();
    ~mmgKHighlightProc();

    class Workers : public omiSingleton<Workers> {
        friend class omiSingleton<Workers>;
        Workers() {}
    public:
        mmgKHighlighterMap map;
    };

    class Patterns : public omiSingleton<Patterns> {
        friend class omiSingleton<Patterns>;
        Patterns() {}
    public:
        cowListString list;
    };

protected:

    void InstallHook(const omuPrimitive* arg);
    void StepTerminatedHook(const modCStep& currentStep);
    void CancelHook(const modCStep& currentStep);
    void SuspendHook(const modCStep& CurrentStep);
    void ResumeHook(const  modCStep& CurrentStep);
    void ValueChangedHook(const modCStep& currentStep);

    void Highlight(const cowListString& pattern);
    void Unhighlight();

private:
    static mmgKHighlighterMap& workers() { return Workers::Instance().map; }
    static cowListString& patterns() { return Patterns::Instance().list; }
    static mmgKHighlighter* FindHighlighter(const cowListString& path);
    static bool Match(const cowListString& pattern, const cowListString& path);

    static bool m_active;
};


#endif  // #ifdef mmgKHighlightProc_h
