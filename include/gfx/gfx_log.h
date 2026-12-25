// Recovered Scaleform 4.1.18 GFx: printf-style logging mixed into GFx classes, and the log state.
// Shared header of the src/ms2/scaleform units (sfr lane): append, do not reorder.
//
// The Log class itself comes from the recovered kernel tree (src/ms2/scaleform/kernel/sf_log.h).
#ifndef MS2_SF_GFX_LOG_H
#define MS2_SF_GFX_LOG_H

#include "gfx_state.h"
#include "../../kernel/sf_log.h"

namespace Scaleform { namespace GFx {

// Mixin giving Derived the LogError/... helpers. Derived supplies GetLog() and IsLogNotNull()
// (the latter is a compile-time "GetLog never returns null"). Base vftable 0x143188dd0.
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase() {}

    virtual bool IsVerboseActionErrors() const { return true; }

    void LogError(const char* pfmt, ...) const;
    // Parse channel message (out of line per Derived in the exe, e.g. LogBase<Stream> 0x14258e410).
    void LogParse(const char* pfmt, ...) const;
    // Script error channel (out of line per Derived, e.g. LogBase<LogState> 0x14246a960).
    void LogScriptError(const char* pfmt, ...) const;
    // Script warning channel, only with verbose action errors (out of line per Derived, e.g. LogBase<LoadProcess>
    // 0x14265ddd0).
    void LogScriptWarning(const char* pfmt, ...) const;
    // General warning channel (out of line per Derived, e.g. LogBase<DisplayObjectBase> 0x1425dbc00).
    void LogWarning(const char* pfmt, ...) const;
    // Action trace channel, only with verbose actions; Derived supplies IsVerboseAction() (out of line per
    // Derived, e.g. LogBase<AS2::ActionLogger> 0x1429673e0).
    void LogAction(const char* pfmt, ...) const;
    // Script message channel (only LogBase<AS2::FnCall> in the exe, 0x142967f60, defined with it).
    void LogScriptMessage(const char* pfmt, ...) const;
    // Parse action trace channel, only with verbose parse actions; Derived supplies IsVerboseParseAction() (only
    // LogBase<Stream> in the exe, 0x142967c30).
    void LogParseAction(const char* pfmt, ...) const;
    // (appended, sfr_gfx_08s2) shape record trace of the parse channel, only with verbose shape parsing; Derived
    // supplies IsVerboseParseShape() (only LogBase<Stream> in the exe, 0x14265ab80).
    void LogParseShape(const char* pfmt, ...) const;

protected:
    bool IsLogNotNull() const { return 0; }
    // Condition of the script channels.
    bool P_IsVerboseActionErrors() const { return ((Derived*)this)->IsVerboseActionErrors(); }
};

template<class Derived>
void LogBase<Derived>::LogError(const char* pfmt, ...) const
{
    va_list argList;
    va_start(argList, pfmt);
    Derived* p    = (Derived*)this;
    Log*     plog = p->GetLog();
    if (p->IsLogNotNull() || plog)
        plog->LogMessageVarg(Log_Error, pfmt, argList);
    va_end(argList);
}

template<class Derived>
void LogBase<Derived>::LogWarning(const char* pfmt, ...) const
{
    va_list argList;
    va_start(argList, pfmt);
    Derived* p    = (Derived*)this;
    Log*     plog = p->GetLog();
    if (p->IsLogNotNull() || plog)
        plog->LogMessageVarg(Log_Warning, pfmt, argList);
    va_end(argList);
}

enum { Log_ScriptWarning = LogChannel_Script | LogMessage_Warning };

template<class Derived>
void LogBase<Derived>::LogScriptWarning(const char* pfmt, ...) const
{
    va_list argList;
    va_start(argList, pfmt);
    Derived* p = (Derived*)this;
    if (p->P_IsVerboseActionErrors())
    {
        Log* plog = p->GetLog();
        if (p->IsLogNotNull() || plog)
            plog->LogMessageVarg(Log_ScriptWarning, pfmt, argList);
    }
    va_end(argList);
}

enum { Log_Action = LogChannel_Action | LogMessage_Text };

template<class Derived>
void LogBase<Derived>::LogAction(const char* pfmt, ...) const
{
    va_list argList;
    va_start(argList, pfmt);
    Derived* p = (Derived*)this;
    if (p->IsVerboseAction())
    {
        Log* plog = p->GetLog();
        if (p->IsLogNotNull() || plog)
            plog->LogMessageVarg(Log_Action, pfmt, argList);
    }
    va_end(argList);
}

// Specialized out of line in sfr_as2_06 (@0x142967430: the movie's verbose-action flag, then the target's log);
// declared so no other unit instantiates the generic one.
namespace AS2 { class Environment; }
template<> void LogBase<AS2::Environment>::LogAction(const char* pfmt, ...) const;

enum { Log_ParseAction = LogChannel_Parse | 3 };

template<class Derived>
void LogBase<Derived>::LogParseAction(const char* pfmt, ...) const
{
#ifndef MS2_GMS2
    va_list argList;
    va_start(argList, pfmt);
    Derived* p = (Derived*)this;
    if (p->IsVerboseParseAction())
    {
        Log* plog = p->GetLog();
        if (p->IsLogNotNull() || plog)
            plog->LogMessageVarg(Log_ParseAction, pfmt, argList);
    }
    va_end(argList);
#else   // MS2_GMS2
    // the library of this client is built without the trace of the file reader
    va_list argList;
    va_start(argList, pfmt);
    va_end(argList);
#endif  // !MS2_GMS2
}

// (appended, sfr_gfx_08s2)
enum { Log_ParseShape = LogChannel_Parse | 1 };

template<class Derived>
void LogBase<Derived>::LogParseShape(const char* pfmt, ...) const
{
#ifndef MS2_GMS2
    va_list argList;
    va_start(argList, pfmt);
    Derived* p = (Derived*)this;
    if (p->IsVerboseParseShape())
    {
        Log* plog = p->GetLog();
        if (p->IsLogNotNull() || plog)
            plog->LogMessageVarg(Log_ParseShape, pfmt, argList);
    }
    va_end(argList);
#else   // MS2_GMS2
    // the library of this client is built without the trace of the file reader
    va_list argList;
    va_start(argList, pfmt);
    va_end(argList);
#endif  // !MS2_GMS2
}

// The Log of a loader or movie; falls back to the global log.
class LogState : public State, public LogBase<LogState>
{
protected:
    Ptr<Log> pLog; // +0x20

public:
    LogState(Log* plog) : State(State_Log), pLog(plog) {}
    virtual ~LogState(); // exe 0x1425b3490

    // Sends the message to GetLog() (exe 0x1425b3970).
    virtual void LogMessageVarg(LogMessageId messageId, const char* pfmt, va_list argList);

    Log* GetLog() const       { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
    bool IsLogNotNull() const { return 1; }

    // exe 0x1425b3940
    void LogMessageByType(LogMessageId messageId, const char* pfmt, ...);
};

}} // namespace Scaleform::GFx

namespace Scaleform {
namespace Render { template<class T> class Matrix2x4; class Cxform; class Color; }
namespace GFx {

// Text of render values for the parse log, written into pbuffer (GFx_Log; exe: Matrix 0x1425b35c0,
// Color 0x1425b36d0, Cxform 0x1425b37b0). Return pbuffer.
char* Format(char* pbuffer, UPInt bufferSize, const Render::Matrix2x4<float>& matrix);
char* Format(char* pbuffer, UPInt bufferSize, const Render::Color& color);
char* Format(char* pbuffer, UPInt bufferSize, const Render::Cxform& cxform);

}} // namespace Scaleform::GFx

#endif
