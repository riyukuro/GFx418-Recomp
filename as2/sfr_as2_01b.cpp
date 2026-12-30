// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13): Scaleform GFx 4.1.18 AS2 StyleSheet prototype methods
// (getStyle, getStyleNames, load, setStyle, transform) and TextField.getFontList.
// MS2-UNIT: sfr_as2_01b
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x1428f8720-0x1428f9630 .text$mn
// MS2-RANGE: 0x1428f9630-0x1428f99f0 .text$mn
// MS2-RANGE: 0x1428f99f0-0x1428f9ba0 .text$mn
// MS2-RANGE: 0x1428f9cf0-0x1428f9f50 .text$mn
// MS2-RANGE: 0x1428fa620-0x1428fa7a0 .text$mn
// MS2-RANGE: 0x1428ebd60-0x1428ec0b0 .text$mn
// MS2-RANGE: 0x142993090-0x142993261 .text$mn
// MS2-RANGE: 0x142993270-0x142993802 .text$mn
// MS2-RANGE: 0x142993dc0-0x142993f5c .text$mn
// MS2-PIN: ??_7MemberVisitor@ObjectInterface@AS2@GFx@Scaleform@@6B@ 0x143215400
// MS2-PIN: ??_7ResourceVisitor@MovieDef@GFx@Scaleform@@6B@ 0x143169d08
// MS2-PIN: ??_7?$RefCountBaseStatImpl@VRefCountImpl@Scaleform@@$0BED@@Scaleform@@6B@ 0x142dc9d48
// MS2-PIN: ??_7?$RefCountBase@VASCSSFileLoader@AS2@GFx@Scaleform@@$0BED@@Scaleform@@6B@ 0x142dc9d48
// MS2-PIN: ??_7ASCSSFileLoader@AS2@GFx@Scaleform@@6B@ 0x1432172f0
// MS2-PIN: ??_7CSSFileLoaderAndParserImpl@AS2@GFx@Scaleform@@6B@ 0x143222848
// MS2-PIN: ??_7CSSStringBuilder@AS2@GFx@Scaleform@@6B@ 0x143222860
// MS2-PIN: ??_7CSSTextFormatLoader@AS2@GFx@Scaleform@@6B@ 0x143222870
// MS2-PIN: ??_7FontNamesVisitor@AS2@GFx@Scaleform@@6B@ 0x143221cb0

#include <stdlib.h>
#include <string.h>

#include "../include/gfx/as2/as2_action.h"
#include "../include/gfx/as2/as2_arrayobject.h"
#include "../include/gfx/as2/as2_builtinobjects.h"
#include "../include/gfx/as2/as2_movieroot.h"
#include "../include/gfx/as2/as2_loadqueue.h"
#include "../include/gfx/gfx_moviedef.h"
#include "../include/gfx/gfx_movieimpl.h"
#include "../include/gfx/gfx_fontlib.h"
#include "../include/gfx/gfx_fontprovider.h"
#include "../include/kernel/sf_std.h"
#include "../include/render/text_styledtext.h"
#include "../include/gfx/text_stylesheet.h"

#ifdef MS2_GMS2
#include "../include/gfx/as2/as2_funcref_gms2.h"
#include "../include/gfx/as2/as2_stringmanager_gms2.h"
#endif  // MS2_GMS2

// Text::StyleManager bodies (text_stylesheet.h does not mix with the AS2 headers).

namespace Scaleform { namespace Render { namespace Text { void TextFormat_SetFontSize(TextFormat* pfmt, float pixels); }}} // exe 0x142981610 (sfr_as2_07p)

namespace Scaleform { namespace GFx { namespace AS2 {

using Render::Text::StyleManagerBase;

// Appends each visited member as a CSS declaration ("font-size:12;") to a rule string.
class CSSStringBuilder : public ObjectInterface::MemberVisitor
{
public:
    Environment* pEnv;  // +8
    String*      pCSS;  // +0x10

    CSSStringBuilder(Environment* penv, String* pcss) : pEnv(penv), pCSS(pcss) {}

    virtual void Visit(const ASString& name, const Value& val, UByte flags);
};

// @0x142993090
void CSSStringBuilder::Visit(const ASString& name, const Value& val, UByte flags)
{
    SF_UNUSED(flags);
    const char* pname = name.ToCStr();
    const char* pcss;
    if (!strcmp(pname, "fontFamily"))          pcss = "font-family";
    else if (!strcmp(pname, "fontSize"))       pcss = "font-size";
    else if (!strcmp(pname, "fontStyle"))      pcss = "font-style";
    else if (!strcmp(pname, "fontWeight"))     pcss = "font-weight";
    else if (!strcmp(pname, "letterSpacing"))  pcss = "letter-spacing";
    else if (!strcmp(pname, "marginLeft"))     pcss = "margin-left";
    else if (!strcmp(pname, "marginRight"))    pcss = "margin-right";
    else if (!strcmp(pname, "textAlign"))      pcss = "text-align";
    else if (!strcmp(pname, "textDecoration")) pcss = "text-decoration";
    else if (!strcmp(pname, "textIndent"))     pcss = "text-indent";
    else                                       pcss = pname;
    pCSS->AppendString(pcss);
    pCSS->AppendString(":");
    {
        ASString str = val.ToString(pEnv);
        pCSS->AppendString(str.ToCStr());
    }
    pCSS->AppendString(";");
}

// Sets the visited style members (AS names, CSS values) on a TextFormat object.
class CSSTextFormatLoader : public ObjectInterface::MemberVisitor
{
public:
    Environment*      pEnv;     // +8
    TextFormatObject* pFormat;  // +0x10

    CSSTextFormatLoader(Environment* penv, TextFormatObject* pformat) : pEnv(penv), pFormat(pformat) {}

    virtual void Visit(const ASString& name, const Value& val, UByte flags);
};

// @0x142993270
void CSSTextFormatLoader::Visit(const ASString& name, const Value& val, UByte flags)
{
    // The SDK body (AS2_StyleSheet.cpp); fontSize goes through the out-of-line SetFontSize copy, as in the exe.
    SF_UNUSED(flags);
    ASString valstr = val.ToString(pEnv);
    const char* pstr = valstr.ToCStr();
    char* temp = NULL;
    unsigned sz = valstr.GetSize();
    if (name == "color")
    {
        UInt32 colval = strtol(pstr+1, &temp, 16);
        pFormat->GetTextFormat().SetColor32(colval);
    }
    else if (name == "display")
    {
    }
    else if (name == "fontFamily")
    {
        pFormat->GetTextFormat().SetFontList(pstr, sz);
    }
    else if (name == "fontSize")
    {
        float num = (float)SFstrtod(pstr, &temp);
        Render::Text::TextFormat_SetFontSize(&pFormat->GetTextFormat(), num);
    }
    else if (name == "fontStyle")
    {
        if ( !strncmp("normal", pstr, (sz < 4) ? sz : 4) )
            pFormat->GetTextFormat().SetItalic(false);
        else if ( !strncmp("italic", pstr, (sz < 9) ? sz : 9) )
            pFormat->GetTextFormat().SetItalic(true);
    }
    else if (name == "fontWeight")
    {
        if ( !strncmp("normal", pstr, (sz < 6) ? sz : 6) )
            pFormat->GetTextFormat().SetBold(false);
        else if ( !strncmp("bold", pstr, (sz < 4) ? sz : 4) )
            pFormat->GetTextFormat().SetBold(true);
    }
    else if (name == "kerning")
    {
        if ( !strncmp("false", pstr, (sz < 5) ? sz : 5) )
            pFormat->GetTextFormat().SetKerning(false);
        else if ( !strncmp("true", pstr, (sz < 4) ? sz : 4) )
            pFormat->GetTextFormat().SetKerning(true);
    }
    else if (name == "letterSpacing")
    {
        float num = (float)SFstrtod(pstr, &temp);
        pFormat->GetTextFormat().SetLetterSpacing(num);
    }
    else if (name == "marginLeft")
    {
        float num = (float)SFstrtod(pstr, &temp);
        pFormat->GetParagraphFormat().SetLeftMargin((unsigned)num);
    }
    else if (name == "marginRight")
    {
        float num = (float)SFstrtod(pstr, &temp);
        pFormat->GetParagraphFormat().SetRightMargin((unsigned)num);
    }
    else if (name == "textAlign")
    {
        if ( !strncmp("left", pstr, (sz < 4) ? sz : 4) )
            pFormat->GetParagraphFormat().SetAlignment( Render::Text::ParagraphFormat::Align_Left );
        else if ( !strncmp("center", pstr, (sz < 6) ? sz : 6) )
            pFormat->GetParagraphFormat().SetAlignment( Render::Text::ParagraphFormat::Align_Center );
        else if ( !strncmp("right", pstr, (sz < 5) ? sz : 5) )
            pFormat->GetParagraphFormat().SetAlignment( Render::Text::ParagraphFormat::Align_Right );
        else if ( !strncmp("justify", pstr, (sz < 7) ? sz : 7) )
            pFormat->GetParagraphFormat().SetAlignment( Render::Text::ParagraphFormat::Align_Justify );
    }
    else if (name == "textDecoration")
    {
        if ( !strncmp("none", pstr, (sz < 4) ? sz : 4) )
            pFormat->GetTextFormat().SetUnderline(false);
        else if ( !strncmp("underline", pstr, (sz < 9) ? sz : 9) )
            pFormat->GetTextFormat().SetUnderline(true);
    }
    else if (name == "textIndent")
    {
        float num = (float)SFstrtod(pstr, &temp);
        pFormat->GetParagraphFormat().SetIndent((int)num);
    }
}

// The SDK's ParagraphFormat::IsLeft/Center/RightAlignment, which test the present bit again.
static SF_FORCEINLINE bool IsAlign(const Render::Text::ParagraphFormat& pf, Render::Text::ParagraphFormat::AlignType a)
{
    return pf.IsAlignmentSet() && pf.GetAlignment() == a;
}

// StyleSheet.prototype.getStyle(name): an object with the style's properties under their AS names, or null.
// @0x1428f8720
void StyleSheetProto::GetStyle(const FnCall& fn)
{
    if (!fn.CheckThisPtr(ObjectInterface::Object_StyleSheet))
    {
        fn.ThisPtrError("StyleSheet");
        return;
    }
    StyleSheetObject* pthis = (StyleSheetObject*)fn.ThisPtr;
    if (!pthis)
        return;
    if (fn.NArgs < 1)
    {
        fn.Result->SetNull();
        return;
    }

    ASString stylename = fn.Arg(0).ToString(fn.Env);
    const Render::Text::Style* pstyle = NULL;
    if (stylename.GetSize() > 0 && stylename.ToCStr()[0] == '.')
        pstyle = ((StyleManagerBase*)pthis->CSS.Data)->GetStyle(StyleManagerBase::CSS_Class, stylename.ToCStr() + 1, stylename.GetSize() - 1);
    else
        pstyle = ((StyleManagerBase*)pthis->CSS.Data)->GetStyle(StyleManagerBase::CSS_Tag, stylename.ToCStr(), stylename.GetSize());
    if (!pstyle)
    {
        fn.Result->SetNull();
        return;
    }

    Ptr<Object> pobj = *SF_HEAP_NEW(fn.Env->GetHeap()) Object(fn.Env);
    ASStringContext* psc = fn.Env->GetSC();
    const Render::Text::TextFormat&      tf = pstyle->mTextFormat;
    const Render::Text::ParagraphFormat& pf = pstyle->mParagraphFormat;
    typedef Render::Text::ParagraphFormat PF;

    if (tf.IsColorSet())
    {
        String colorStr;
        colorStr.AppendChar('#');
        UInt32 color = tf.GetColor32();
        const char* refstr = "0123456789ABCDEF";
        UByte comp = (UByte)(color >> 16);
        colorStr.AppendChar(refstr[comp >> 4]);
        colorStr.AppendChar(refstr[comp & 0x0F]);
        comp = (UByte)(color >> 8);
        colorStr.AppendChar(refstr[comp >> 4]);
        colorStr.AppendChar(refstr[comp & 0x0F]);
        comp = (UByte)color;
        colorStr.AppendChar(refstr[comp >> 4]);
        colorStr.AppendChar(refstr[comp & 0x0F]);
        pobj->SetMember(fn.Env, psc->CreateString("color"), psc->CreateString(colorStr));
    }
    if (tf.IsFontListSet())
        pobj->SetMember(fn.Env, psc->CreateString("fontFamily"),
            psc->CreateString(tf.GetFontList()));
    if (tf.IsFontSizeSet())
        pobj->SetMember(fn.Env, psc->CreateString("fontSize"),
            (Number)tf.GetFontSize());
    if (tf.IsItalicSet())
        pobj->SetMember(fn.Env, psc->CreateString("fontStyle"),
            tf.IsItalic() ? psc->CreateString("italic") : psc->CreateString("normal"));
    if (tf.IsBoldSet())
        pobj->SetMember(fn.Env, psc->CreateString("fontWeight"),
            tf.IsBold() ? psc->CreateString("bold") : psc->CreateString("normal"));
    if (tf.IsKerningSet())
        pobj->SetMember(fn.Env, psc->CreateString("kerning"),
            tf.IsKerning() ? psc->CreateString("true") : psc->CreateString("false"));
    if (tf.IsLetterSpacingSet())
        pobj->SetMember(fn.Env, psc->CreateString("letterSpacing"),
            (Number)tf.GetLetterSpacing());
    if (pf.IsLeftMarginSet())
        pobj->SetMember(fn.Env, psc->CreateString("marginLeft"),
            (Number)pf.GetLeftMargin());
    if (pf.IsRightMarginSet())
        pobj->SetMember(fn.Env, psc->CreateString("marginRight"),
            (Number)pf.GetRightMargin());
    if (pf.IsAlignmentSet())
        pobj->SetMember(fn.Env, psc->CreateString("textAlign"),
            IsAlign(pf, PF::Align_Left) ? psc->CreateString("left") :
            IsAlign(pf, PF::Align_Center) ? psc->CreateString("center") :
            IsAlign(pf, PF::Align_Right) ? psc->CreateString("right") :
            psc->CreateString("justify"));
    if (tf.IsUnderlineSet())
        pobj->SetMember(fn.Env, psc->CreateString("textDecoration"),
            tf.IsUnderline() ? psc->CreateString("underline") : psc->CreateString("none"));
    if (pf.IsIndentSet())
        pobj->SetMember(fn.Env, psc->CreateString("textIndent"),
            (Number)pf.GetIndent());

    fn.Result->SetAsObject(pobj);
}

// ArrayObject::PushBack (0x142971ba0), which the exe inlines here.
static SF_FORCEINLINE void PushElem(ArrayObject* parr, const Value& val)
{
    parr->Elements.PushBack(SF_HEAP_AUTO_NEW(parr) Value(val));
}

// StyleSheet.prototype.getStyleNames(): an array of the style names (class styles with their leading '.').
// MS2-FUNCTIONAL: the exe schedules the element allocation info store and the Value type test differently.
// @0x1428f9630
void StyleSheetProto::GetStyleNames(const FnCall& fn)
{
    if (!fn.CheckThisPtr(ObjectInterface::Object_StyleSheet))
    {
        fn.ThisPtrError("StyleSheet");
        return;
    }
    StyleSheetObject* pthis = (StyleSheetObject*)fn.ThisPtr;
    if (!pthis)
        return;

    Ptr<ArrayObject> parr = *static_cast<ArrayObject*>(fn.Env->OperatorNew(fn.Env->GetBuiltin(ASBuiltin_Array)));
    ASStringContext* psc = fn.Env->GetSC();
    String           name;
    const Text::StyleManager* pcss = reinterpret_cast<const Text::StyleManager*>(pthis->CSS.Data);
    for (Text::StyleHash::ConstIterator it = pcss->GetStyles().Begin(); it != pcss->GetStyles().End(); ++it)
    {
        name.Clear();
        if (it->First.Type == StyleManagerBase::CSS_Class)
            name.AppendChar('.');
        name += it->First.Value;
        ASString str(psc->CreateString(name.ToCStr(), name.GetSize()));
        PushElem(parr, Value(str));
    }
    fn.Result->SetAsObject(parr);
}

// The loader Load queues: reads the CSS file and parses it into the sheet (sfr_as2_03ad / sfr_as2_06 bodies).
class CSSFileLoaderAndParserImpl : public ASCSSFileLoader
{
public:
    int      Unrecovered_10;
    wchar_t* Buffer;
    int      BufferLen;

    CSSFileLoaderAndParserImpl() : Unrecovered_10(0), Buffer(0), BufferLen(0) {}
    virtual ~CSSFileLoaderAndParserImpl();
    virtual void Load(const String& fileName, FileOpener* opener);
    virtual void Init(Environment* penv, Object* sheet);
};

// StyleSheet.prototype.load(url): queues the CSS load; true once queued, false without an argument.
// @0x1428f99f0
void StyleSheetProto::Load(const FnCall& fn)
{
    if (!fn.CheckThisPtr(ObjectInterface::Object_StyleSheet))
    {
        fn.ThisPtrError("StyleSheet");
        return;
    }
    StyleSheetObject* pthis = (StyleSheetObject*)fn.ThisPtr;
    if (!pthis)
        return;
    if (fn.NArgs == 0)
    {
        fn.Result->SetBool(false);
        return;
    }

    ASString url = fn.Arg(0).ToString(fn.Env);
    // the style manager's State (+0x28): Loading
    *(int*)&pthis->CSS.Data[5] = 1;
    Ptr<ASCSSFileLoader> ploader = *SF_NEW CSSFileLoaderAndParserImpl();
    static_cast<MovieRoot*>(fn.Env->GetTarget()->GetMovieImpl()->pASMovieRoot)
        ->AddCssLoadQueueEntry(pthis, ploader, url.ToCStr());
    fn.Result->SetBool(true);
}

// StyleSheet.prototype.setStyle(name, style): replaces the style with the object's properties as CSS, or removes it
// when the style is missing or null.
// @0x1428f9cf0
void StyleSheetProto::SetStyle(const FnCall& fn)
{
    if (!fn.CheckThisPtr(ObjectInterface::Object_StyleSheet))
    {
        fn.ThisPtrError("StyleSheet");
        return;
    }
    StyleSheetObject* pthis = (StyleSheetObject*)fn.ThisPtr;
    if (!pthis || fn.NArgs < 1)
        return;

    if (fn.NArgs < 2 || fn.Arg(1).IsNull()) // the exe tests type NULLTYPE (0x1428f9d60 cmp byte ptr [rax],1)
    {
        ASString name = fn.Arg(0).ToString(fn.Env);
        if (name.GetSize() > 0)
        {
            const char* pname = name.ToCStr();
            if (pname[0] == '.')
                reinterpret_cast<Text::StyleManager*>(pthis->CSS.Data)->ClearStyle(Text::StyleManager::KeyType(1), pname, SF_MAX_UPINT);
            else
                reinterpret_cast<Text::StyleManager*>(pthis->CSS.Data)->ClearStyle(Text::StyleManager::KeyType(0), pname, SF_MAX_UPINT);
        }
        return;
    }
    else
    {
        ASString name   = fn.Arg(0).ToString(fn.Env);
        Object*  pstyle = fn.Arg(1).ToObject(fn.Env);
        if (!pstyle)
            return;
        String css;
        css.AppendString(name.ToCStr());
        css.AppendChar('{');
        CSSStringBuilder builder(fn.Env, &css);
        pstyle->VisitMembers(fn.Env->GetSC(), &builder, 0, 0);
        css.AppendChar('}');
        reinterpret_cast<Text::StyleManager*>(pthis->CSS.Data)->ParseCSS(css.ToCStr(), css.GetSize());
    }
}

// StyleSheet.prototype.transform(style): a TextFormat with the style object's properties.
// MS2-FUNCTIONAL register allocation only: the exe takes the string context in r9 and zeroes r9 (nargs) after it, as in ArrayConcat (sfr_as2_01); same inline OperatorNew/GetBuiltin as the exact ArraySlice
// @0x1428fa620
void StyleSheetProto::Transform(const FnCall& fn)
{
    if (!fn.CheckThisPtr(ObjectInterface::Object_StyleSheet))
    {
        fn.ThisPtrError("StyleSheet");
        return;
    }
    StyleSheetObject* pthis = (StyleSheetObject*)fn.ThisPtr;
    if (!pthis || fn.NArgs < 1)
        return;

    Object* pstyle = fn.Arg(0).ToObject(fn.Env);
    if (!pstyle)
        return;
#ifndef MS2_GMS2
    Ptr<Object> pformat = *fn.Env->OperatorNew(fn.Env->GetBuiltin(ASBuiltin_TextFormat));
#else   // MS2_GMS2
    Ptr<Object> pformat = *fn.Env->OperatorNew(
        GlobalContext_GetStringManager(fn.Env->StringContext.pContext)->GetBuiltin(ASBuiltin_TextFormat));
#endif  // !MS2_GMS2
    CSSTextFormatLoader loader(fn.Env, (TextFormatObject*)pformat.GetPtr());
    pstyle->VisitMembers(fn.Env->GetSC(), &loader, 0, 0);
    fn.Result->SetAsObject(pformat);
}

// Collects the names of the fonts a movie defines.
class FontNamesVisitor : public MovieDef::ResourceVisitor
{
public:
    StringHash<String>* pNames;

    FontNamesVisitor(StringHash<String>* pnames) : pNames(pnames) {}

    virtual void Visit(MovieDef*, Resource* presource, ResourceId, const char*);
};

// @0x142993dc0
void FontNamesVisitor::Visit(MovieDef*, Resource* presource, ResourceId, const char*)
{
    if (presource->GetResourceType() == Resource::RT_Font)
    {
        String name(((FontResource*)presource)->GetName());
        pNames->Set(name, name);
    }
}

// ArrayObject::PushBack, inlined.
static SF_FORCEINLINE void LqArrayPushBack(ArrayObject* parr, const Value& val)
{
    parr->Elements.PushBack(SF_HEAP_AUTO_NEW(parr) Value(val));
}

// TextField.getFontList(): the names of the movie's fonts, the font library's and the font provider's.
// MS2-FUNCTIONAL: LTCG knows the Value copy ctor (0x1429237f0) keeps no pointer to name, so it holds the type byte in
// r12b across the Reserve call and rematerialises the 0x7fff... size mask in r9; our cl keeps the mask in r12.
// @0x1428ebd60
void TextFieldCtorFunction::GetFontList(const FnCall& fn)
{
    MovieImpl*         proot     = fn.Env->GetTarget()->GetMovieImpl();
    MovieDef*          pmoviedef = ((MovieInterface418*)proot)->GetMovieDef();
    StringHash<String> fontnames;
    FontNamesVisitor   visitor(&fontnames);
    pmoviedef->VisitResources(&visitor, MovieDef::ResVisit_Fonts);

    StateBag*     pstates   = proot->GetStateBag();
    FontLib*      pfontlib = pstates->GetFontLib();
    if (pfontlib)
        pfontlib->LoadFontNames(fontnames);
    FontProvider* pprovider = Ptr<FontProvider>(*(FontProvider*)pstates->GetStateAddRef(State::State_FontProvider));
    if (pprovider)
        pprovider->LoadFontNames(fontnames);

    Ptr<ArrayObject> parr = *SF_HEAP_NEW(fn.Env->GetHeap()) ArrayObject(fn.Env);
    for (StringHash<String>::ConstIterator it = fontnames.Begin(); it != fontnames.End(); ++it)
    {
        Value name(fn.Env->CreateString(it->First));
        LqArrayPushBack(parr, name);
    }
    fn.Result->SetAsObject(parr);
}

}}} // namespace Scaleform::GFx::AS2
