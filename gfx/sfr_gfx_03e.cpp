// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13): Scaleform GFx 4.1.18 GFx_TextField (TextField: the
// dynamic and input text instances, a document view of the text and its editor; the document listener that
// forwards the view's and editor's notifications to the field).
// Queue unit sfr_gfx_03 is split along its original sources: this file is GFx_TextField.
// MS2-UNIT: sfr_gfx_03e
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x1425b5290-0x1425b6580 .text$mn
// MS2-RANGE: 0x1425b65e0-0x1425b6fe0 .text$mn
// MS2-RANGE: 0x1425b6fe0-0x1425b8250 .text$mn
// MS2-RANGE: 0x1425b8250-0x1425bb530 .text$mn
// MS2-RANGE: 0x1425beab0-0x1425beb10 .text$mn
// MS2-RANGE: 0x1425bc060-0x1425bc080 .text$mn
// MS2-PIN: ??_7TextField@GFx@Scaleform@@6B?$RefCountBaseWeakSupport@VDisplayObjectBase@GFx@Scaleform@@$0BEC@@2@@ 0x143189ac8
// MS2-PIN: ??_7TextField@GFx@Scaleform@@6B?$LogBase@VDisplayObjectBase@GFx@Scaleform@@@12@@ 0x143189e60
// MS2-PIN: ??_7TextDocumentListener@TextField@GFx@Scaleform@@6B@ 0x143189a68
// MS2-PIN: ??_7?$RefCountBase@VFilter@Render@Scaleform@@$01@Scaleform@@6B@ 0x14315ac70
// MS2-PIN: ??_7Filter@Render@Scaleform@@6B@ 0x14315ac78
// MS2-PIN: ??_7BlurFilterImpl@Render@Scaleform@@6B@ 0x14315ac90
// MS2-PIN: ??_7BlurFilter@Render@Scaleform@@6B@ 0x14315aca8
// MS2-PIN: ??_7ShadowFilter@Render@Scaleform@@6B@ 0x14315acc0
// MS2-PIN: ??_7GlowFilter@Render@Scaleform@@6B@ 0x14315acd8
// MS2-PIN: ??_7FontHandle@GFx@Scaleform@@6B@ 0x143189e70
// MS2-PIN: ??_7FontHandle@Text@Render@Scaleform@@6B@ 0x1431899e8
// MS2-PIN: ??_7DocumentListener@DocView@Text@Render@Scaleform@@6B@ 0x143189a08
// MS2-PIN: ??_7?$RefCountBaseStatImpl@VRefCountImpl@Scaleform@@$0EO@@Scaleform@@6B@ 0x14318ea90
// MS2-PIN: ??_7?$RefCountBaseStatImpl@VRefCountNTSImpl@Scaleform@@$0EO@@Scaleform@@6B@ 0x143184c98
// MS2-PIN: ??_7?$RefCountBase@VFontHandle@Text@Render@Scaleform@@$0EO@@Scaleform@@6B@ 0x1431899e0
// MS2-PIN: ??_7?$RefCountBaseNTS@VDocumentListener@DocView@Text@Render@Scaleform@@$0EO@@Scaleform@@6B@ 0x143189a00
// MS2-PIN: ??_G?$RefCountBase@VFontHandle@Text@Render@Scaleform@@$0EO@@Scaleform@@UEAAPEAXI@Z 0x1425b6010
// MS2-PIN: ??_G?$RefCountBaseStatImpl@VRefCountNTSImpl@Scaleform@@$0EO@@Scaleform@@UEAAPEAXI@Z 0x1425b6070
// MS2-PIN: ??_G?$RefCountBaseNTS@VDocumentListener@DocView@Text@Render@Scaleform@@$0EO@@Scaleform@@UEAAPEAXI@Z 0x1425b60d0
// MS2-PIN: ??_G?$RefCountBaseStatImpl@VRefCountImpl@Scaleform@@$0EO@@Scaleform@@UEAAPEAXI@Z 0x1425b6130
// MS2-PIN: ??_GFontHandle@GFx@Scaleform@@UEAAPEAXI@Z 0x1425b61f0

#include "../include/gfx/gfx_textfield.h"
#include "../include/gfx/gfx_movieimpl.h"
#include "../include/gfx/gfx_fontmanager.h"
#include "../include/gfx/gfx_fonthandle.h"
#include "../include/gfx/gfx_moviedef.h"
#include "../include/gfx/gfx_state.h"
#include "../include/gfx/text_editorkit.h"
#include "../include/gfx/text_stylesheet.h"
#include "../include/gfx/gfx_statictextcharacter.h"
#include "../include/gfx/gfx_imemanager.h"
#include "../include/gfx/gfx_movieimplstates.h"
#include "../include/gfx/gfx_valueinfo.h"
#include "../include/render/render_filters.h"
#include "../include/gfx/gfx_loaderimpl.h"
#include "../include/gfx/gfx_imagecreator.h"
#include "../include/gfx/gfx_imageresource.h"
#include "../include/render/text_styledtext.h"

// The debug log of the kernel (the warnings of ProcessImageTags).
namespace Scaleform { void LogDebugMessage(LogMessageId id, const char* fmt, ...); }

namespace Scaleform { namespace GFx {

// The text replacement state (the full class is in sfr_gfx_02f); the fields only ask whether it wraps the lines
// itself.
class Translator : public State
{
public:
    unsigned WWMode; // +0x18 Translator::WordWrappingTypes
    bool HandlesCustomWordWrapping() const { return WWMode != 0; }
};

// DisplayObjectBase::StateChanged_* bits (GetStateChangeFlags).
enum
{
    StateChanged_FontLib      = 0x1,
    StateChanged_FontMap      = 0x2,
    StateChanged_FontProvider = 0x4,
    StateChanged_Translator   = 0x8,
    StateChanged_Fonts        = StateChanged_FontLib | StateChanged_FontMap | StateChanged_FontProvider | StateChanged_Translator
};
// MovieImpl::Flags2: the movie's registered fonts changed since the last advance.
enum { Flag2_RegisteredFontsChanged = 0x2 };

// The shadowStyle / shadowColor state of an AS2 field. 0x40 bytes.
struct TextField::ShadowParams : public NewOverrideBase<0x143>   // StatMV_ActionScript_Mem
{
    UInt32                   ShadowColor;    // +0x00
    ASString                 ShadowStyleStr; // +0x08
    ArrayLH<Render::PointF>  ShadowOffsets;  // +0x10
    ArrayLH<Render::PointF>  TextOffsets;    // +0x28
};

// The field's editor (the document view keeps it as the render-side base).
static inline Text::EditorKit* EditorOf(Render::Text::DocView* pdoc)
{
    return static_cast<Text::EditorKit*>(pdoc->GetEditorKit());
}

// The movie's translator, with a reference (NULL when none is set).
static inline Ptr<Translator> TranslatorOf(MovieImpl* proot)
{
    return *static_cast<Translator*>(proot->GetStateBag()->GetStateAddRef(State::State_Translator));
}

// @0x1425b5290
template<>
void InteractiveObject::ModifyOptimizedPlayListLocal<TextField>()
{
    // the two flag bits are tested as shifted bytes (exe shr/test al), not one folded mask compare
    switch (static_cast<TextField*>(this)->TextField::CheckAdvanceStatus(
        ((UByte)(Flags >> 21) & 1) && !((UByte)(Flags >> 22) & 1)))
    {
    case 1:  AddToOptimizedPlayList(); break;
    case -1: MarkToRemoveFromOptimizedPlayList(); break;
    }
}

// ---- GFx::FontHandle (the handle a field's formats keep: the font and the movie it came from)

// Out of line, as in the exe: GetInitialFormats calls it.
// @0x1425b5800
SF_NOINLINE FontHandle::FontHandle(Render::Text::FontManagerBase* pmgr, Render::Font* pfont, const char* name, unsigned flags,
                       MovieDef* psourceMovieDef)
    : Render::Text::FontHandle(pmgr, pfont, name, flags), pSourceMovieDef(psourceMovieDef)
{
}

}} // namespace Scaleform::GFx

namespace Scaleform { namespace Render { namespace Text {
// @0x1425b5e40
FontHandle::~FontHandle()
{
    // the SDK member is Ptr<Font>: its dtor runs after the vtable store
    reinterpret_cast<Ptr<Font>&>(pFont).~Ptr();
}
}}} // namespace Scaleform::Render::Text

namespace Scaleform { namespace GFx {

// (the exe has only the deleting dtor, 0x1425b61f0, with this body inlined)
// (0x1425b61f0, the pinned deleting dtor, inlines this body and the base dtor; the base dtor releases pFont through its SDK Ptr<Font> view so the vtable store comes first, as in the exe)
// (inline: sfr_gfx_05d has the same inline body; the exe has no out-of-line copy)
inline FontHandle::~FontHandle()
{
    if (pFontManager)
        static_cast<FontManager*>(pFontManager)->RemoveFontHandle(this);
    if (pFont)
        pFont->Release();
    *(Render::Font* volatile*)&pFont = 0;
}

// ---- TextField

// @0x1425b5930
TextField::TextField(TextFieldDef* def, MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot,
                     InteractiveObject* parent, ResourceId id)
    : InteractiveObject(pbindingDefImpl, pasRoot, parent, id), pDef(def)
{
    pImageDescAssoc = NULL;
    if (pbindingDefImpl)
        pBinding = &pbindingDefImpl->GetResourceBinding();
    else
        pBinding = NULL;
    Flags = 0;
    FocusedControllerIdx = ~0u;
    Alignment = def->Alignment;
    if (def->IsPassword()) Flags |= Flags_Password; else Flags &= ~Flags_Password;
    if (def->IsHtml()) Flags |= Flags_Html; else Flags &= ~Flags_Html;
    Flags |= Flags_MouseWheelEnabled;
    pShadow = NULL;

    MovieImpl* proot = pasRoot->GetMovieImpl();
    Ptr<Render::Text::Allocator> palloc = proot->GetTextAllocator();
    FontManager* pfontMgr = proot->FindFontManager(pbindingDefImpl);
    if (!pfontMgr && parent)
        pfontMgr = parent->GetFontManager();
    if (!pfontMgr)
        pfontMgr = proot->FindFontManager(NULL);
    pDocument = *SF_HEAP_NEW(proot->GetMovieHeap()) Render::Text::DocView(palloc, pfontMgr, GetLog());
    pDocument->SetDocumentListener(&TextDocListener);
    pDocument->GetStyledText()->SetNewLine0D();

    if (def->IsBorder())
    {
        pDocument->SetBackgroundColor(Render::Color(255, 255, 255, 255).ToColor32());
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
        pDocument->SetBorderColor(Render::Color(0, 0, 0, 255).ToColor32());
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }
    SetInitialFormatsAsDefault();
    if (def->MaxLength > 0)
        pDocument->SetMaxLength(def->MaxLength);
    pDocument->SetViewRect(def->TextRect);
    if (def->DoesUseDeviceFont())
    {
        pDocument->SetUseDeviceFont();
        pDocument->SetAAForReadability();
    }
    if (def->IsMultiline())
        pDocument->SetMultiline();
    else
        pDocument->ClearMultiline();
    // a multiline word-wrapped field keeps its width
    const bool autoSizeByX = (def->IsAutoSize() && !(def->IsWordWrap() && def->IsMultiline()));
    const bool autoSizeByY = def->IsAutoSize();
    if (autoSizeByX)
        pDocument->SetAutoSizeX();
    if (autoSizeByY)
        pDocument->SetAutoSizeY();
    if (def->IsWordWrap())
        pDocument->SetWordWrap();
    if (IsPassword())
        pDocument->SetPasswordMode();
    if (def->IsAAForReadability())
        pDocument->SetAAForReadability();
    Render::Text::EditorKitBase* peditor = pDocument->GetEditorKit();
    if (!(peditor ? peditor->IsReadOnly() : pDef->IsReadOnly()) || def->IsSelectable())
        CreateEditorKit();
    SetCompleteReformatReq();
}

// @0x1425b5ea0
TextField::~TextField()
{
    delete pImageDescAssoc;
    pImageDescAssoc = NULL;
    pDocument->Close();
    delete pShadow;
}

// The document listener: the line format callback is wanted only when the translator wraps the lines itself.
TextField* TextField::TextDocumentListener::GetTextField() const
{
    return (TextField*)(((UByte*)this) -
        ((UByte*)&(((TextField*)this)->TextDocListener) -
        (UByte*)((TextField*)this)));
}

// @0x1425b58d0
TextField::TextDocumentListener::TextDocumentListener()
    : DocumentListener(Mask_OnScroll | Mask_OnMaxScrollChanged | Mask_OnViewChanged)
{
    Ptr<Translator> ptrans = TranslatorOf(GetTextField()->GetMovieImpl());
    if (ptrans)
    {
        if (ptrans->HandlesCustomWordWrapping())
        {
            HandlersMask |= Mask_OnLineFormat;
        }
    }
}

// @0x1425beab0
void TextField::TextDocumentListener::TranslatorChanged()
{
    Ptr<Translator> ptrans = TranslatorOf(GetTextField()->GetMovieImpl());
    if (ptrans && ptrans->HandlesCustomWordWrapping())
        HandlersMask |= Mask_OnLineFormat;
    else
        HandlersMask &= ~Mask_OnLineFormat;
}

// The image the HTML <img id=...> tag named idStr refers to.
// @0x1425b65e0
void TextField::AddIdImageDescAssoc(const char* idStr, Render::Text::ImageDesc* pdesc)
{
    if (!pImageDescAssoc)
        pImageDescAssoc = SF_HEAP_AUTO_NEW(this) StringHashLH<Ptr<Render::Text::ImageDesc> >;
    pImageDescAssoc->Set(idStr, pdesc);
}

// @0x1425b67d0
void TextField::AdvanceFrame(bool nextFrame, float framePos)
{
    SF_UNUSED(framePos);
    UByte stateFlags = GetStateChangeFlags();
    bool  textSet    = false;
    if (((stateFlags & StateChanged_Fonts) || ((UByte)(GetMovieImpl()->Flags2 >> 1) & 1)) && pDocument)
    {
        InteractiveObject::Flags &= ~Mask_ReqPartialAdvance;
        pDocument->SetCompleteReformatReq();
        SetCompleteReformatReq();
        if (stateFlags & StateChanged_Translator)
        {
            TextDocListener.TranslatorChanged();
            SetTextValue(OriginalTextValue.ToCStr(), (Flags & Flags_OriginalIsHtml) != 0, true);
            textSet = true;
        }
    }
    InteractiveObject::Flags &= ~Mask_ChangedFlags;
    if ((UByte)(Flags >> 14) & 1)
    {
        Flags &= ~Flags_ForceOneTimeAdvance;
        ModifyOptimizedPlayListLocal<TextField>();
    }
    if (HasAvmObject())
    {
        Text::StyleManager* pss = const_cast<Text::StyleManager*>(GetAvmObjImpl()->ToAvmTextFieldBase()->GetStyleSheet());
        if (pss)
        {
            if (pss->IsLoadingFinished())
            {
                pss->SetState(Text::StyleManager::Ready);
                ModifyOptimizedPlayListLocal<TextField>();
                if (!textSet)
                {
                    SetCompleteReformatReq();
                    SetTextValue(OriginalTextValue.ToCStr(), (Flags & Flags_OriginalIsHtml) != 0, true);
                }
            }
            else if (pss->IsError())
            {
                pss->SetState(Text::StyleManager::Ready);
                ModifyOptimizedPlayListLocal<TextField>();
            }
        }
    }
    if (nextFrame)
    {
        if (((UByte)(Flags >> 15) & 1) && HasAvmObject())
            GetAvmObjImpl()->ToAvmTextFieldBase()->UpdateTextFromVariable();
        Flags |= Flags_NextFrame;
    }
    else
        Flags &= ~Flags_NextFrame;

    Text::EditorKit* peditor = EditorOf(pDocument);
    if (peditor)
    {
        MovieImpl* proot = GetMovieImpl();
        if (proot->IsFocused(this) || peditor->IsMouseCaptured())
            peditor->Advance(Double(proot->TimeElapsed) / 1000000.0);
    }
    if ((UByte)(Flags >> 16) & 1)
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
}

// 1: the field needs to be on the optimized advance list (and is not), -1: it needs to leave it, 0: no change.
// @0x1425b6fe0
int TextField::CheckAdvanceStatus(bool playingNow)
{
    int rv = 0;
    // CanAdvanceChar: not marked for removal, as a shifted byte test (exe shr/not/test al)
    bool advanceDisabled = IsAdvanceDisabled() || !(bool)((UByte)~(DisplayObjectBase::Flags >> 6) & 1);
    if (!advanceDisabled)
    {
        // a field with a variable is always playing
        bool playing = (Flags & Flags_ForceOneTimeAdvance) != 0 || (Flags & Flags_ForceAdvance) != 0;

        if (!playing)
        {
            // the cursor of a focused editable field blinks; a drag selection scrolls
            MovieImpl*       proot   = GetMovieImpl();
            Text::EditorKit* peditor = EditorOf(pDocument);
            if (IsVisibleFlagSet() && peditor &&
                ((!peditor->IsReadOnly() && proot->IsFocused(this)) || peditor->IsMouseCaptured()))
                playing = true;
        }

        if (playing && !playingNow)
            rv = 1;
        else if (!playing && playingNow)
            rv = -1;
    }
    else if (playingNow)
        rv = -1;

    if (rv != 1)
    {
        if (HasAvmObject())
        {
            // a style sheet still loading keeps the field advancing
            const Text::StyleManager* pss = GetAvmObjImpl()->ToAvmTextFieldBase()->GetStyleSheet();
            if (pss && (pss->IsLoading() || pss->IsLoadingFinished()))
                rv = 1;
        }
    }
    return rv;
}

// The field is read-only / selectable: the editor's state once it exists, the definition's before.
// @0x1425b9b10
bool TextField::IsReadOnly() const
{
    Render::Text::EditorKitBase* peditor = pDocument->GetEditorKit();
    return peditor ? peditor->IsReadOnly() : pDef->IsReadOnly();
}

// @0x1425b9b50
bool TextField::IsSelectable() const
{
    Text::EditorKit* peditor = EditorOf(pDocument);
    return peditor ? peditor->IsSelectable() : pDef->IsSelectable();
}

// (sfr21) the small TextField overrides (no unwind data; the full-exe link found no object for them).
// @0x1425b7f10
CharacterDef* TextField::GetCharacterDef() const
{
    return pDef;
}

// The hand when the field asks for it, the I-beam over selectable text, else the interactive object's.
// @0x1425b81c0
unsigned TextField::GetCursorType() const
{
    if ((UByte)(Flags >> 5) & 1)   // Flags_HandCursor
        return MouseCursorEvent::HAND;
    if (IsSelectable())
        return MouseCursorEvent::IBEAM;
    return InteractiveObject::GetCursorType();
}

// @0x1425b95e0
CharacterDef::CharacterDefType TextField::GetType() const
{
    return CharacterDef::TextField;
}

// @0x1425b9ad0
bool TextField::IsFocusRectEnabled() const
{
    return false;
}

// @0x1425ba610
bool TextField::OnLosingKeyboardFocus(InteractiveObject*, unsigned, FocusMovedType)
{
    return true;
}

// The text changed: the AVM side hears of it and the field is laid out again.
// @0x1425b9da0
void TextField::NotifyChanged()
{
    if (HasAvmObject())
        GetAvmObjImpl()->ToAvmTextFieldBase()->NotifyChanged();
    SetDirtyFlag();
}

// @0x1425bc060
void TextField::SetDirtyFlag()
{
    static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
}

// @0x1425b91a0
const Text::StyleManager* TextField::GetStyleSheet() const
{
    if (HasAvmObject())
        return GetAvmObjImpl()->ToAvmTextFieldBase()->GetStyleSheet();
    return NULL;
}

// @0x1425b9730
bool TextField::HasStyleSheet() const
{
    if (HasAvmObject())
        return GetAvmObjImpl()->ToAvmTextFieldBase()->HasStyleSheet();
    return false;
}

// The IME's composition string: emptied (ClearCompositionString), made (CreateCompositionString) and committed
// into the text character by character, as typed, up to the field's maximum length.
// @0x1425b71a0
void TextField::ClearCompositionString()
{
    if (pDocument->GetEditorKit())
    {
        Ptr<Text::CompositionString> pcs =
            static_cast<Text::CompositionString*>(pDocument->GetEditorKit()->GetCompositionString());
        if (pcs)
            pcs->SetText(L"");
        SetDirtyFlag();
    }
}

// @0x1425b77a0
void TextField::CreateCompositionString()
{
    Text::EditorKit* peditor = EditorOf(pDocument);
    if (peditor)
    {
        Ptr<Text::CompositionString> pcs = peditor->CreateCompositionString();
        pcs->SetText(L"");
        pcs->SetPosition(EditorOf(pDocument)->GetCursorPos());
        SetDirtyFlag();
    }
}

// @0x1425b75f0
void TextField::CommitCompositionString(const wchar_t* pstr, UPInt len)
{
    if (pDocument->GetEditorKit())
    {
        Ptr<Text::CompositionString> pcs =
            static_cast<Text::CompositionString*>(pDocument->GetEditorKit()->GetCompositionString());
        if (pcs)
        {
            if (!pstr)
            {
                pstr = pcs->GetText();
                len  = pcs->GetLength();
            }
            else if (len == SF_MAX_UPINT)
                len = SFwcslen(pstr);

            // check for max length
            UPInt docLen = pDocument->GetStyledText()->GetLength();
            UPInt maxLen;
            if (pDocument->HasMaxLength())
                maxLen = pDocument->GetMaxLength();
            else
                maxLen = SF_MAX_UPINT;

            EditorOf(pDocument)->SetCursorPos(pcs->GetPosition(), false);
            for (UPInt i = 0; i < len && docLen < maxLen; ++i)
            {
                if (EditorOf(pDocument)->OnChar(pstr[i]))
                    ++docLen;
            }
            pcs->SetText(L"");
            pcs->SetPosition(EditorOf(pDocument)->GetCursorPos());
            if (HasAvmObject())
                GetAvmObjImpl()->ToAvmTextFieldBase()->UpdateVariable();
            NotifyChanged();
        }
    }
}

// @0x1425b7f80
const wchar_t* TextField::GetCompositionString()
{
    Ptr<Render::Text::CompositionStringBase> pcs = pDocument->GetEditorKit()->GetCompositionString();
    if (pcs)
        return pcs->GetText();
    return NULL;
}

// @0x1425b7fe0
UPInt TextField::GetCompositionStringLength() const
{
    if (pDocument->GetEditorKit())
    {
        Ptr<Render::Text::CompositionStringBase> pcs = pDocument->GetEditorKit()->GetCompositionString();
        if (pcs)
            return pcs->GetLength();
    }
    return 0;
}

// @0x1425b8040
UPInt TextField::GetCompositionStringPosition() const
{
    if (pDocument->GetEditorKit())
    {
        Ptr<Render::Text::CompositionStringBase> pcs = pDocument->GetEditorKit()->GetCompositionString();
        if (pcs)
            return pcs->GetPosition();
    }
    return SF_MAX_UPINT;
}

// The field's editor, made on first use with the definition's read-only / selectable state and the movie's
// clipboard and key map.
// @0x1425b7840
Ptr<Text::EditorKit> TextField::CreateEditorKit()
{
    Ptr<Text::EditorKit> peditor = EditorOf(pDocument);
    if (!peditor)
    {
        peditor = *SF_HEAP_AUTO_NEW(this) Text::EditorKit(pDocument);
        if (pDef->IsReadOnly())
            peditor->SetReadOnly();
        if (pDef->IsSelectable())
            peditor->SetSelectable();
        Ptr<TextClipboard> pclipBoard =
            *static_cast<TextClipboard*>(GetMovieImpl()->GetStateBag()->GetStateBagImpl()->GetStateAddRef(State::State_TextClipboard));
        peditor->SetClipboard(pclipBoard);
        Ptr<TextKeyMap> pkeymap =
            *static_cast<TextKeyMap*>(GetMovieImpl()->GetStateBag()->GetStateBagImpl()->GetStateAddRef(State::State_TextKeyMap));
        peditor->SetKeyMap(pkeymap);
        if ((UByte)(Flags >> 8) & 1)   // DoesUseRichClipboard, a shifted byte test
            peditor->SetUseRichClipboard();
        else
            peditor->ClearUseRichClipboard();
    }
    return peditor;
}

// @0x1425b7a00
Ptr<Render::TreeNode> TextField::CreateRenderNode(Render::ContextImpl::Context& context) const
{
    Ptr<Render::TreeText> ptreeText = *context.CreateEntry<Render::TreeText>();
    ptreeText->Init(pDocument);
    return ptreeText;
}

// @0x1425b7aa0
void TextField::TextDocumentListener::Editor_OnChanged(Render::Text::EditorKitBase& editor)
{
    SF_UNUSED(editor);
    TextField* ptextField = GetTextField();
    ptextField->pDocument->GetText(&ptextField->OriginalTextValue);
    if (ptextField->HasAvmObject())
        ptextField->GetAvmObjImpl()->ToAvmTextFieldBase()->UpdateVariable();
    ptextField->NotifyChanged();
}

// @0x1425b7b80
void TextField::TextDocumentListener::Editor_OnCursorMoved(Render::Text::EditorKitBase& editor)
{
    SF_UNUSED(editor);
    GetTextField()->SetDirtyFlag();
}

// @0x1425b7b40
void TextField::TextDocumentListener::Editor_OnCursorBlink(Render::Text::EditorKitBase& editor, bool cursorState)
{
    SF_UNUSED2(editor, cursorState);
    GetTextField()->SetDirtyFlag();
}

// @0x1425b7f40
String TextField::TextDocumentListener::GetCharacterPath()
{
    String path;
    GetTextField()->GetAbsolutePath(&path);
    return path;
}

// The selection's ends and the caret (AS2 Selection natives).
// @0x1425b7df0
UPInt TextField::GetBeginIndex() const
{
    if (pDocument->GetEditorKit())
        return EditorOf(pDocument)->GetBeginSelection();
    return 0;
}

// @0x1425b8220
UPInt TextField::GetEndIndex() const
{
    if (pDocument->GetEditorKit())
        return EditorOf(pDocument)->GetEndSelection();
    return 0;
}

// @0x1425b7e70
SPInt TextField::GetCaretIndex() const
{
    if (!IsReadOnly() || IsSelectable())
    {
        Text::EditorKit* peditor = EditorOf(pDocument);
        if (peditor)
            return peditor->GetCursorPos();
    }
    return -1;
}

// @0x1425b81a0
SPInt TextField::GetCursorPos() const
{
    Text::EditorKit* peditor = EditorOf(pDocument);
    if (peditor)
        return peditor->GetCursorPos();
    return -1;
}

// @0x1425b7220
void TextField::ClearIdImageDescAssoc()
{
    delete pImageDescAssoc;
    pImageDescAssoc = NULL;
}

// @0x1425b7e20
RectF TextField::GetBounds(const Matrix& t) const
{
    return t.EncloseTransform(pDocument->GetViewRect());
}

// @0x1425b80b0
Render::RectF TextField::GetCursorBounds(UPInt charIndex, float* phitTestX, float* phitTestY)
{
    Text::EditorKit* peditor = EditorOf(pDocument);
    if (peditor)
    {
        Render::RectF newCursorRect(0, 0, 0, 0);
        if (peditor->CalcCursorRectOnScreen(charIndex, &newCursorRect, NULL, NULL, false))
        {
            if (phitTestX)
                *phitTestX = float(pDocument->GetHScrollOffset());
            if (phitTestY)
                *phitTestY = float(pDocument->GetVScrollOffset());
            return newCursorRect;
        }
    }
    if (phitTestX)
        *phitTestX = 0;
    if (phitTestY)
        *phitTestY = 0;
    return Render::RectF(0, 0, 0, 0);
}

// The style sheet's URL zones: one per run of adjacent text with the same link, each keeping a copy of its text
// for the hover / press styles.
// @0x1425b72a0
void TextField::CollectUrlZones()
{
    if (!pCSSData)
        return;
    memset(pCSSData->MouseState, 0, sizeof(pCSSData->MouseState));
    pCSSData->UrlZones.RemoveAll();

    Render::Text::StyledText* ptext = pDocument->GetStyledText();
    String  url;
    UPInt   urlStart = 0, urlLen = 0;
    for (unsigned i = 0, n = ptext->GetParagraphsCount(); i < n; ++i)
    {
        const Render::Text::Paragraph* ppara = ptext->GetParagraph(i);
        for (Render::Text::Paragraph::FormatRunIterator it = ppara->GetIterator(); !it.IsFinished(); ++it)
        {
            UPInt runPos = it->Index + ppara->GetStartIndex();
            if (!it->pFormat->IsUrlSet())
                continue;
            if (!url.IsEmpty())
            {
                if (runPos == urlStart + urlLen && url == it->pFormat->GetUrl())
                    urlLen += it->Length;
                else
                {
                    CSSHolderBase::UrlZone zone;
                    zone.SavedFmt = *pDocument->GetStyledText()->CopyStyledText(urlStart, urlStart + urlLen);
                    pCSSData->UrlZones.InsertRange(urlStart, urlLen, zone);
                    url.Clear();
                }
            }
            if (url.IsEmpty())
            {
                urlStart = runPos;
                urlLen   = it->Length;
                url      = it->pFormat->GetUrl();
            }
        }
    }
    if (!url.IsEmpty())
    {
        CSSHolderBase::UrlZone zone;
        zone.SavedFmt = *pDocument->GetStyledText()->CopyStyledText(urlStart, urlStart + urlLen);
        pCSSData->UrlZones.InsertRange(urlStart, urlLen, zone);
    }
}


// The interactive-object flags (+0xb8; the field's own Flags word hides the member name).
static inline UInt32 IntObjFlagsOf(const TextField* ptf)
{
    return ptf->InteractiveObject::Flags;
}

// The position in pixels (the geometry keeps twips).
// @0x1425b95f0
Double TextField::GetX() const
{
    GeomDataType geomData;
    const_cast<TextField*>(this)->UpdateAndGetGeomData(&geomData);
    return Render::TwipsToPixels(Double(geomData.X));
}

// @0x1425b9690
Double TextField::GetY() const
{
    GeomDataType geomData;
    const_cast<TextField*>(this)->UpdateAndGetGeomData(&geomData);
    return Render::TwipsToPixels(Double(geomData.Y));
}

// The default text color without its alpha.
// @0x1425b9360
UInt32 TextField::GetTextColor32() const
{
    Color c(pDocument->GetDefaultTextFormat()->GetColor32());
    return (((UInt32)c.GetRed() << 8 | c.GetGreen()) << 8) | c.GetBlue();
}

// The formatted text's size in pixels.
// @0x1425b93d0
Double TextField::GetTextHeight() const
{
    return Render::TwipsToPixels(pDocument->GetTextHeight());
}

// @0x1425b9400
Double TextField::GetTextWidth() const
{
    return Render::TwipsToPixels(pDocument->GetTextWidth());
}

// The characters the editor accepts (NULL: any, or no editor).
// @0x1425b90a0
const String* TextField::GetRestrict() const
{
    const Text::EditorKit* peditor = static_cast<const Text::EditorKit*>(pDocument->GetEditorKit());
    return peditor ? peditor->GetRestrict() : NULL;
}

// The shadow style string as last set (empty before).
// @0x1425b9100
ASString TextField::GetShadowStyle() const
{
    return (pShadow ? pShadow->ShadowStyleStr : GetStringManager()->CreateEmptyString());
}

// The text, or the HTML text when asked for and the field is HTML; with a style sheet the HTML is the original
// source text.
// @0x1425b91e0
ASString TextField::GetText(bool reqHtml) const
{
    ASStringManager* pmgr = GetStringManager();
    if (reqHtml)
    {
        if (HasStyleSheet())
        {
            // return original html if CSS is set
            return pmgr->CreateString(OriginalTextValue);
        }
        else
        {
            // For non-HTML field, non-HTML text is returned.
            if (IsHtml())
                return pmgr->CreateString(pDocument->GetHtml());
            else
                return pmgr->CreateString(pDocument->GetText());
        }
    }
    else
    {
        return pmgr->CreateString(pDocument->GetText());
    }
}

// The field takes the focus only from its own controller (any once none is set).
// @0x1425b9a60
bool TextField::IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx) const
{
    return (FocusedControllerIdx == ~0u || FocusedControllerIdx == controllerIdx) &&
           InteractiveObject::IsFocusAllowed(proot, controllerIdx);
}

// @0x1425b9a30
bool TextField::IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx)
{
    return (FocusedControllerIdx == ~0u || FocusedControllerIdx == controllerIdx) &&
           InteractiveObject::IsFocusAllowed(proot, controllerIdx);
}

// @0x1425b9a90
bool TextField::IsFocusEnabled(FocusMovedType fmt) const
{
    if (HasAvmObject())
        return GetAvmObjImpl()->ToAvmTextFieldBase()->IsFocusEnabled(fmt);
    return false;
}

// Tab reaches a visible, editable field unless tabEnabled says no (undefined: the AVM side decides).
// @0x1425b9b90
bool TextField::IsTabable() const
{
    if (!GetVisible() || IsReadOnly())
        return false;
    UInt32 tabEnabled = IntObjFlagsOf(this) & InteractiveObject::Mask_TabEnabled;
    if (tabEnabled == 0)
    {
        if (HasAvmObject())
            return GetAvmObjImpl()->ToAvmTextFieldBase()->IsTabable();
    }
    else if (tabEnabled != InteractiveObject::Mask_TabEnabled)
        return false;
    return true;
}

// @0x1425b9770
void TextField::HighlightCompositionStringText(UPInt pos, UPInt len, unsigned hcategory)
{
    if (!pDocument->GetEditorKit())
        return;
    Ptr<Text::CompositionString> pcs =
        static_cast<Text::CompositionString*>(pDocument->GetEditorKit()->GetCompositionString());
    if (pcs)
    {
        pcs->HighlightText(pos, len, (Text::IMEStyle::Category)hcategory);
        SetDirtyFlag();
    }
}

// The view scrolled: the AVM side's onScroller.
// @0x1425ba710
void TextField::TextDocumentListener::OnScroll(Render::Text::DocView&)
{
    TextField* ptf = GetTextField();
    if (ptf->HasAvmObject())
        ptf->GetAvmObjImpl()->ToAvmTextFieldBase()->OnScroll();
}

// Inside the view rectangle (an invisible field is missed when asked to ignore those).
// @0x1425ba750
bool TextField::PointTestLocal(const PointF& pt, UByte hitTestMask) const
{
    if ((UByte)(IntObjFlagsOf(this) >> 11) & 1)
        return false;
    if ((hitTestMask & HitTest_IgnoreInvisible) && !GetVisible())
        return false;
    return pDocument->GetViewRect().Contains(pt);
}

// The wheel scrolls the text when mouseWheelEnabled.
// @0x1425ba680
bool TextField::OnMouseWheelEvent(int mwDelta)
{
    if ((UByte)(Flags >> 7) & 1)   // Flags_MouseWheelEnabled, as a shifted byte test (exe shr/test al)
    {
        int vscroll = (int)pDocument->GetVScrollOffset();
        vscroll -= mwDelta;
        if (vscroll < 0)
            vscroll = 0;
        if (vscroll > (int)pDocument->GetMaxVScroll())
            vscroll = (int)pDocument->GetMaxVScroll();
        pDocument->SetVScrollOffset((unsigned)vscroll);
        SetDirtyFlag();
        return true;
    }
    return false;
}

// Whether mouse mouseIndex is over the zone of urlRange still (false once another zone overlapping it is hit).
// @0x1425b9c20
bool TextField::IsUrlTheSame(unsigned mouseIndex, const Range& urlRange)
{
    bool rv = true;
    if (pCSSData)
    {
        for (unsigned i = 0, zonesNum = (unsigned)pCSSData->UrlZones.Count(); i < zonesNum; ++i)
        {
            if (pCSSData->UrlZones[i].Intersects(urlRange))
            {
                if (pCSSData->MouseState[mouseIndex].UrlZoneIndex != i + 1)
                {
                    rv = false;
                    break;
                }
            }
        }
    }
    return rv;
}

// The last position of mouse mouseIndex (the movie keeps four mouse states; without the player layout their
// storage is opaque here).
static inline const Render::PointF& MouseLastPositionOf(MovieImpl* proot, unsigned mouseIndex)
{
    const MouseState* pms =
        mouseIndex >= 4 ? NULL : reinterpret_cast<const MouseState*>(proot->MouseState0_1260) + mouseIndex;
    return pms->GetLastPosition();
}

// @0x1425b9cc0
bool TextField::IsUrlUnderMouseCursor(unsigned mouseIndex, Render::PointF* ppnt, Range* purlRangePos)
{
    MovieImpl* proot = GetMovieImpl();
    if (!proot)
        return false;
    Render::PointF mousePos = MouseLastPositionOf(proot, mouseIndex);
    Matrix worldMat;
    GetWorldMatrix(&worldMat);
    Render::PointF pnt(Render::PointF::NoInit);
    worldMat.TransformByInverse(&pnt, mousePos);
    if (ppnt)
        *ppnt = pnt;
    return pDocument->IsUrlAtPoint(pnt.x, pnt.y, purlRangePos);
}

// A character for the editor: an editable or selectable field takes it from its focusing controller, after the
// AVM side let it through.
// @0x1425b9de0
bool TextField::OnCharEvent(UInt32 wcharCode, unsigned controllerIdx)
{
    if (GetMovieImpl() && pDocument->GetEditorKit())
    {
        if (IsReadOnly() && !IsSelectable())
            return true;
        if (FocusedControllerIdx == controllerIdx &&
            GetAvmObjImpl()->ToAvmTextFieldBase()->OnCharEvent(wchar_t(wcharCode), controllerIdx))
            EditorOf(pDocument)->OnChar(wcharCode);
    }
    return true;
}

// Loaded: the definition's initial text is set and laid out, then the field joins the play list; its geometry
// is taken now unless it already has some.
// @0x1425b9ec0
void TextField::OnEventLoad()
{
    if (pDef->DefaultText.GetLength() > 0)
        SetTextValue(pDef->DefaultText.ToCStr(), IsHtml(), false);
    else
        SetTextValue("", IsHtml(), false);
    pDocument->Format();
    InteractiveObject::OnEventLoad();
    if (!pGeomData)
    {
        GeomDataType geomData;
        UpdateAndGetGeomData(&geomData, true);
    }
}

// Unloaded: the IME manager is looked up (its focus handling is compiled out) and the text's layout is
// invalidated before the base unload.
// @0x1425b9fc0
void TextField::OnEventUnload()
{
    SetUnloading();
    MovieImpl* proot = GetMovieImpl();
    if (proot)
        Ptr<IMEManagerBase> pimeManager = proot->GetIMEManager();
    static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    InteractiveObject::OnEventUnload();
}

// The host's on-screen keyboard (state 8; no other unit needs it yet): told when an editable field gains or loses
// the focus.
class VirtualKeyboardInterface : public State
{
public:
    enum { State_VirtualKeyboardInterface = 8 };
    VirtualKeyboardInterface() : State(StateType(State_VirtualKeyboardInterface)) {}
    virtual void OnInputTextfieldFocusIn(bool multiline, const Render::RectF& textBox) = 0;   // 1
    virtual void OnInputTextfieldFocusOut() = 0;                                               // 2
};

static inline Ptr<VirtualKeyboardInterface> GetVirtualKeyboardInterfaceOf(MovieImpl* proot)
{
    return *static_cast<VirtualKeyboardInterface*>(
        proot->GetStateBag()->GetStateAddRef(State::StateType(VirtualKeyboardInterface::State_VirtualKeyboardInterface)));
}

// TwipsToPixels(RectF) of GFx_Types.h
static inline Render::RectF RectTwipsToPixels(const Render::RectF& r)
{
    return Render::RectF(Render::TwipsToPixels(r.x1), Render::TwipsToPixels(r.y1),
                         Render::TwipsToPixels(r.x2), Render::TwipsToPixels(r.y2));
}

inline bool MovieImpl::IsFocused(const InteractiveObject* ch, unsigned controllerIdx) const
{
    Ptr<InteractiveObject> focused = FocusGroups[FocusGroupIndexes[controllerIdx]].LastFocused;
    return focused.GetPtr() == ch;
}

// A selectable field selects all of its text when the keyboard moves the focus in (unless noAutoSelection) and
// shows its cursor; losing the focus drops the selection (unless alwaysShowSelection). The on-screen keyboard
// hears of it, and an editable field starts advancing to blink the cursor.
// @0x1425ba020
void TextField::OnFocus(FocusEventType event, InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx,
                        FocusMovedType fmt)
{
    if (IsSelectable())
    {
        if (event == InteractiveObject::SetFocus)
        {
            if (!((UByte)(Flags >> 10) & 1) && fmt == GFx_FocusMovedByKeyboard)   // !IsNoAutoSelection()
            {
                // SetSelection(0, len), inlined
                SPInt beginIndex = 0;
                SPInt endIndex = (SPInt)pDocument->GetLength();
                if (!pDocument->GetEditorKit())
                    CreateEditorKit();
                if (pDocument->GetEditorKit())
                {
                    beginIndex = Alg::Max((SPInt)0, beginIndex);
                    endIndex   = Alg::Max((SPInt)0, endIndex);
                    UPInt len = pDocument->GetLength();
                    beginIndex = Alg::Min((SPInt)len, beginIndex);
                    endIndex   = Alg::Min((SPInt)len, endIndex);
                    EditorOf(pDocument)->SetSelection((UPInt)beginIndex, (UPInt)endIndex);
                    SetDirtyFlag();
                }
            }
            FocusedControllerIdx = controllerIdx;
            if (pDocument->GetEditorKit())
            {
                EditorOf(pDocument)->OnSetFocus();
                SetDirtyFlag();
                // the SDK keeps a raw pointer: the state bag's reference is dropped at once
                VirtualKeyboardInterface* vki = GetVirtualKeyboardInterfaceOf(GetMovieImpl()).GetPtr();
                if (vki)
                {
                    Matrix worldMat;
                    GetWorldMatrix(&worldMat);
                    Render::RectF worldRect = RectTwipsToPixels(GetBounds(worldMat));
                    vki->OnInputTextfieldFocusIn(pDocument->IsMultiline(), worldRect);
                }
            }
        }
        else if (event == InteractiveObject::KillFocus)
        {
            FocusedControllerIdx = ~0u;
            if (pDocument->GetEditorKit())
            {
                if (!((UByte)(Flags >> 9) & 1))   // !DoesAlwaysShowSelection()
                    EditorOf(pDocument)->ClearSelection();
                EditorOf(pDocument)->OnKillFocus();
                SetDirtyFlag();
                VirtualKeyboardInterface* vki = GetVirtualKeyboardInterfaceOf(GetMovieImpl()).GetPtr();
                if (vki)
                    vki->OnInputTextfieldFocusOut();
            }
        }
    }

    if (IsReadOnly() && !IsSelectable())
    {
        if (event != InteractiveObject::KillFocus && !IsFocusEnabled(fmt))
            return;
        InteractiveObject::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);
        return;
    }
    ResetBlink(event == InteractiveObject::SetFocus, event == InteractiveObject::SetFocus);
    InteractiveObject::OnFocus(event, oldOrNewFocusCh, controllerIdx, fmt);
    if (pDocument->GetEditorKit() && EditorOf(pDocument)->HasCursor())
    {
        Flags |= Flags_ForceOneTimeAdvance;
        if (!IsInPlayList())
            AddToPlayList();
        ModifyOptimizedPlayListLocal<TextField>();
    }
}

// TextField::IsOverwriteMode / SetOverwriteMode on the field's document (inline in the exe).
static inline bool IsOverwriteModeOf(Render::Text::DocView* pdoc)
{
    if (pdoc->HasEditorKit())
        return EditorOf(pdoc)->IsOverwriteMode();
    return false;
}

static inline void SetOverwriteModeOf(Render::Text::DocView* pdoc, bool overwMode)
{
    if (pdoc->HasEditorKit())
    {
        if (overwMode)
            EditorOf(pdoc)->SetOverwriteMode();
        else
            EditorOf(pdoc)->ClearOverwriteMode();
    }
}

// A key for the focused field: the AVM side hears it first, then the editor of an editable or selectable field
// (Insert toggles overwrite mode). The focus group's handled bit is set.
// @0x1425ba3e0
bool TextField::OnKeyEvent(const EventId& id, int* pkeyMask)
{
    MovieImpl* proot = GetMovieImpl();
    unsigned focusGroup = proot->FocusGroupIndexes[unsigned(id.KeyboardIndex)];
    if (!((*pkeyMask) & ((1 << focusGroup) & 0xFFFF /* the focused-item-handled bits */)))
    {
        if (proot && proot->IsFocused(this, id.KeyboardIndex))
        {
            if (HasAvmObject())
                GetAvmObjImpl()->ToAvmTextFieldBase()->OnKeyEvent(id, pkeyMask);
            if (pDocument->HasEditorKit() && (!IsReadOnly() || IsSelectable()))
            {
                if (id.Id == EventId::Event_KeyDown)
                {
                    EditorOf(pDocument)->OnKeyDown(int(id.KeyCode), KeyModifiers(id.KeysState));
                    // toggle overwrite/insert modes
                    if (id.KeyCode == Key::Insert)
                    {
                        SetOverwriteModeOf(pDocument, !IsOverwriteModeOf(pDocument));
                    }
                }
                else if (id.Id == EventId::Event_KeyUp)
                    EditorOf(pDocument)->OnKeyUp(int(id.KeyCode), KeyModifiers(id.KeysState));
            }
            (*pkeyMask) |= ((1 << focusGroup) & 0xFFFF);
            return true;
        }
    }
    return false;
}

// @0x1425ba620
bool TextField::OnMouseEvent(const EventId& event)
{
    PropagateMouseEvent(event);
    if (HasAvmObject())
        return GetAvmObjImpl()->ToAvmTextFieldBase()->OnMouseEvent(event);
    return false;
}

// The text filters' blending flags as blur filter mode bits.
static inline unsigned TextFilterFlagsToMode(UInt8 flags)
{
    unsigned mode = (flags & Render::TreeText::FilterFlag_KnockOut) ? unsigned(Render::BlurFilterParams::Mode_Knockout) : 0u;
    if (flags & Render::TreeText::FilterFlag_HideObject)
        mode |= Render::BlurFilterParams::Mode_HideObject;
    if (flags & Render::TreeText::FilterFlag_FineBlur)
        mode |= Render::BlurFilterParams::Mode_Highlight;
    return mode;
}

// The filters of the text node as a filter set, made once from up to three text filters (blur, glow, drop
// shadow); NULL when the text has none.
// @0x1425b8250
const Render::FilterSet* TextField::GetFilters() const
{
    if (GetRenderNode() && !pFilters)
    {
        Render::TreeText* ptextNode = static_cast<Render::TreeText*>(GetRenderNode());
        Render::TreeText::Filter filters[3];
        UPInt n = ptextNode->GetFilters(filters, 3);
        if (n > 0)
        {
            pFilters = *SF_NEW Render::FilterSet;
            for (UPInt i = 0; i < n; ++i)
            {
                const Render::TreeText::Filter& tf = filters[i];
                switch (tf.Type)
                {
                case Render::TreeText::Filter_Blur:
                    {
                        Ptr<Render::BlurFilter> pf = *SF_NEW Render::BlurFilter(tf.Blur.BlurX, tf.Blur.BlurY);
                        pf->GetParams().Strength = tf.Blur.Strength / 100.f;
                        pFilters->AddFilter(pf);
                    }
                    break;
                case Render::TreeText::Filter_DropShadow:
                    {
                        Ptr<Render::ShadowFilter> pf = *SF_NEW Render::ShadowFilter(
                            float(tf.DropShadow.Angle * 3.14159265358979323846 / 180.0), tf.DropShadow.Distance,
                            tf.DropShadow.BlurX, tf.DropShadow.BlurY);
                        pf->GetParams().Strength  = tf.DropShadow.Strength / 100.f;
                        pf->GetParams().Colors[0] = tf.DropShadow.Color;
                        pf->GetParams().Mode      = TextFilterFlagsToMode(tf.DropShadow.Flags);
                        pFilters->AddFilter(pf);
                    }
                    break;
                case Render::TreeText::Filter_Glow:
                    {
                        Ptr<Render::GlowFilter> pf = *SF_NEW Render::GlowFilter(tf.Glow.BlurX, tf.Glow.BlurY);
                        pf->GetParams().Strength  = tf.Glow.Strength / 100.f;
                        pf->GetParams().Colors[0] = tf.Glow.Color;
                        pf->GetParams().Mode      = TextFilterFlagsToMode(tf.Glow.Flags);
                        pFilters->AddFilter(pf);
                    }
                    break;
                default:;
                }
            }
        }
        else
            pFilters = NULL;
    }
    return pFilters;
}

// The definition's font, through the binding (NULL, with an error logged, when it is missing or no font).
// @0x1425b87f0
FontResource* TextField::GetFontResource()
{
    if (!pDef->FontId.GetIdIndex())
        return NULL;
    ResourceBindData fontData = pBinding->GetResourceData(pDef->pFont);
    if (!fontData.pResource)
    {
        Ptr<Log> plog = GetLog();
        if (plog)
            plog->LogError("Resource for font id = %d is not found in text field id = %d, def text = '%s'",
                           pDef->FontId.GetIdIndex(), unsigned(UInt16(Id)), pDef->DefaultText.ToCStr());
    }
    else if (fontData.pResource->GetResourceType() != Resource::RT_Font)
    {
        Ptr<Log> plog = GetLog();
        if (plog)
            plog->LogError("Font id = %d is referring to non-font resource in text field id = %d, def text = '%s'",
                           pDef->FontId.GetIdIndex(), unsigned(UInt16(Id)), pDef->DefaultText.ToCStr());
    }
    else
        return static_cast<FontResource*>(fontData.pResource.GetPtr());
    return NULL;
}

// The display properties in pixels, percent and degrees, all of them set.
// @0x1425b8e60
void TextField::GetPosition(GFx::Value::DisplayInfo* pinfo)
{
    GeomDataType geomData;
    UpdateAndGetGeomData(&geomData, false);
    Double x = Render::TwipsToPixels(Double(geomData.X));
    Double y = Render::TwipsToPixels(Double(geomData.Y));
    Double rotation = geomData.Rotation;
    Double xscale = geomData.XScale;
    Double yscale = geomData.YScale;
    Double alpha = GetCxform().M[0][3] * 100.f;
    bool visible = GetVisible();
    Double zscale = geomData.ZScale;
    Double z = geomData.Z;
    Double xrotation = geomData.XRotation;
    Double yrotation = geomData.YRotation;
    pinfo->Set(x, y, rotation, xscale, yscale, alpha, visible, z, xrotation, yrotation, zscale);
}

// Hit under the mouse: a selectable field (or any, when testing all) is the hit itself, as is a link of an HTML
// field; otherwise the first enclosing sprite that acts as a button takes it.
// @0x1425b9430
DisplayObjectBase::TopMostResult TextField::GetTopMostMouseEntity(const PointF& pt, TopMostDescr* pdescr)
{
    pdescr->pResult = NULL;
    if (((UByte)(IntObjFlagsOf(this) >> 11) & 1) || !GetVisible() || pdescr->pIgnoreMC == this)
        return TopMost_FoundNothing;

    PointF localPt(PointF::NoInit);
    TransformPointToLocal(&localPt, pt, true, NULL);
    if (ClipDepth == 0 && PointTestLocal(localPt, HitTest_TestShape))
    {
        if (pdescr->TestAll || IsSelectable() ||
            (!IsSelectable() && IsHtml() && pDocument->MayHaveUrl() &&
             pDocument->IsUrlAtPoint(localPt.x, localPt.y, NULL)))
        {
            pdescr->pResult = this;
            return TopMost_Found;
        }
        for (InteractiveObject* pparent = GetParent(); pparent && pparent->IsSprite(); pparent = pparent->GetParent())
        {
            if (pdescr->TestAll || (pparent->HasAvmObject() && pparent->GetAvmIntObj()->ActsAsButton()))
            {
                if (!pdescr->pIgnoreMC || pparent != pdescr->pIgnoreMC)
                {
                    pdescr->pResult = pparent;
                    return TopMost_Found;
                }
            }
        }
    }
    pdescr->LocalPt = localPt;
    pdescr->pResult = NULL;
    return TopMost_Continue;
}

// ---- batch 2c draft (sfr33): insert before the closing namespace of sfr_gfx_03e.cpp ----

// The definition's font and layout as the initial text and paragraph formats: the font by id through the binding,
// or by class through the exports (used as the font name when it is no exported resource); the font's name, its
// style unless the text is HTML, and a handle on it unless device fonts are used.
// @0x1425b8910
void TextField::GetInitialFormats(Render::Text::TextFormat* ptextFmt, Render::Text::ParagraphFormat* pparaFmt)
{
    ptextFmt->InitByDefaultValues();
    pparaFmt->InitByDefaultValues();

    ResourceBindData fontData;
    bool lookForResource = true;
    if (pDef->FontId.GetIdIndex())
        fontData = pBinding->GetResourceData(pDef->pFont);
    else if (pDef->FontClass.GetSize() > 0)
    {
        Ptr<MovieDefImpl> md = GetResourceMovieDef();
        if (!GetMovieImpl()->FindExportedResource(md, &fontData, pDef->FontClass))
        {
            ptextFmt->SetFontName(pDef->FontClass);
            lookForResource = false;
        }
    }
    if (lookForResource && (pDef->FontId.GetIdIndex() || pDef->FontClass.GetSize() > 0))
    {
        if (!fontData.pResource)
        {
            Ptr<Log> plog = GetLog();
            if (plog)
            {
                if (pDef->FontId.GetIdIndex())
                    plog->LogError("Resource for font id = %d is not found in text field id = %d, def text = '%s'",
                                   pDef->FontId.GetIdIndex(), unsigned(UInt16(Id)), pDef->DefaultText.ToCStr());
                else
                    plog->LogError("Resource for font class = '%s' is not found in text field id = %d, def text = '%s'",
                                   pDef->FontClass.ToCStr(), unsigned(UInt16(Id)), pDef->DefaultText.ToCStr());
            }
        }
        else if (fontData.pResource->GetResourceType() != Resource::RT_Font)
        {
            Ptr<Log> plog = GetLog();
            if (plog)
                plog->LogError("Font id = %d is referring to non-font resource in text field id = %d, def text = '%s'",
                               pDef->FontId.GetIdIndex(), unsigned(UInt16(Id)), pDef->DefaultText.ToCStr());
        }
        else
        {
            FontResource* pfontRes = static_cast<FontResource*>(fontData.pResource.GetPtr());
            if (pfontRes)
            {
                Render::Font* pfont = pfontRes->GetFont();
                ptextFmt->SetFontName(pfont->GetName());
                // HTML sets its own fonts by name.
                if (!pDef->HasFlag(TextFieldDef::Flags_Html))
                {
                    ptextFmt->SetBold(pfont->IsBold());
                    ptextFmt->SetItalic(pfont->IsItalic());
                    if (!pDef->HasFlag(TextFieldDef::Flags_UseDeviceFont) && pfont->IsResolved())
                    {
                        Ptr<FontHandle> pfontHandle =
                            *SF_NEW FontHandle(NULL, pfont, NULL, 0, fontData.pBinding->GetOwnerDefImpl());
                        ptextFmt->SetFontHandle(pfontHandle);
                    }
                }
            }
        }
    }
    unsigned twips = unsigned(pDef->TextHeight);
    ptextFmt->SetFontSizeInFixp(twips <= 0x10000 ? twips : 0xFFFFu);
    ptextFmt->SetColorARGB(pDef->ColorV.ToColor32());

    Render::Text::ParagraphFormat defaultParagraphFmt;
    switch (pDef->Alignment)
    {
    case TextFieldDef::ALIGN_LEFT:    pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Left); break;
    case TextFieldDef::ALIGN_RIGHT:   pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Right); break;
    case TextFieldDef::ALIGN_CENTER:  pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Center); break;
    case TextFieldDef::ALIGN_JUSTIFY: pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Justify); break;
    }
    if (pDef->HasFlag(TextFieldDef::Flags_HasLayout))
    {
        pparaFmt->SetLeftMargin(unsigned(Render::TwipsToPixels(pDef->LeftMargin)));
        pparaFmt->SetRightMargin(unsigned(Render::TwipsToPixels(pDef->RightMargin)));
        pparaFmt->SetIndent(int(Render::TwipsToPixels(pDef->Indent)));
        pparaFmt->SetLeading(int(Render::TwipsToPixels(pDef->Leading)));
    }
}

// The images of <img> tags: each url names an exported image (or a protocol image the image creator loads); the
// image goes into the tag's image descriptor, sized by the tag (or the image, in twips) and moved up by its height
// plus the vertical space, and the document is reformatted.
// MS2-FUNCTIONAL 0x1425ba7d0: same code and frame; the exe keeps resBindData and pimgRes out of the cookie-guarded slots
#ifndef MS2_GMS2
#pragma strict_gs_check(push, on)
#endif  // !MS2_GMS2
// @0x1425ba7d0
void TextField::ProcessImageTags(Render::Text::StyledText::HTMLImageTagInfoArray& imageInfoArray)
{
    UPInt n = imageInfoArray.GetSize();

    if (n > 0)
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();

    for (UPInt i = 0; i < n; ++i)
    {
        Render::Text::StyledText::HTMLImageTagInfo& imgTagInfo = imageInfoArray[i];

        ResourceBindData resBindData;
        Ptr<MovieDefImpl> md = GetResourceMovieDef();
        if (md)
        {
            // img:// and imgps:// urls go to the image creator, the others are export names.
            bool userImageProtocol = LoaderImpl::IsProtocolImage(imgTagInfo.Url);
            if (!userImageProtocol)
            {
                if (!GetMovieImpl()->FindExportedResource(md, &resBindData, imgTagInfo.Url))
                {
                    if (GetLog())
                        GetLog()->LogWarning("ProcessImageTags: can't find a resource for export name '%s'\n",
                                             imgTagInfo.Url.ToCStr());
                    continue;
                }
            }
            if (userImageProtocol || resBindData.pResource->GetResourceType() == Resource::RT_Image)
            {
                Ptr<Render::Image> img;
                if (!userImageProtocol)
                {
#ifndef MS2_GMS2
                    Ptr<ImageResource> pimgRes = GetMovieImpl()->GetImageResourceByLinkageId(GetResourceMovieDef(),
                                                                                             imgTagInfo.Url.ToCStr());
#else   // MS2_GMS2
                    MovieImpl* pmovie = GetMovieImpl();
                    const char* purl = imgTagInfo.Url.ToCStr();
                    Ptr<ImageResource> pimgRes = pmovie->GetImageResourceByLinkageId(GetResourceMovieDef(), purl);
#endif  // !MS2_GMS2
                    if (!pimgRes)
                    {
                        if (GetLog())
                            GetLog()->LogWarning("ProcessImageTags: can't load the image '%s'\n",
                                                 imgTagInfo.Url.ToCStr());
                        continue;
                    }
                    if (pimgRes->GetImage()->GetImageType() != Render::ImageBase::Type_ImageBase)
                        img = static_cast<Render::Image*>(pimgRes->GetImage());
                    else
                    {
                        if (!Ptr<ImageCreator>(*static_cast<ImageCreator*>(md->GetStateAddRef(State::State_ImageCreator))))
                            LogDebugMessage(Log_Warning, "ImageCreator is null in ProcessImageTags");
                        else
                        {
                            ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, Memory::GetHeapByAddress(this),
                                                  1, Resource::Use_Bitmap);
                            img = *Ptr<ImageCreator>(*static_cast<ImageCreator*>(md->GetStateAddRef(State::State_ImageCreator)))
                                       ->CreateImage(cinfo, static_cast<Render::ImageSource*>(pimgRes->GetImage()));
                        }
                    }
                }
                else
                {
                    MemoryHeap* pimageHeap = md->GetWeakLib()->GetImageHeap();
                    ImageCreateInfo cinfo(ImageCreateInfo::Create_FileImage, pimageHeap, 0, Resource::Use_Bitmap);
#ifndef MS2_GMS2
                    Ptr<State> pregistry = *md->GetStateAddRef(State::State_ImageFileHandlerRegistry);
                    Ptr<State> popener   = *md->GetStateAddRef(State::State_FileOpener);
                    cinfo.SetStates(md->GetLog(), popener, reinterpret_cast<ImageFileHandlerRegistry*>(pregistry.GetPtr()));
#else   // MS2_GMS2
                    cinfo.SetStates(md->GetLog(), Ptr<State>(*md->GetStateAddRef(State::State_FileOpener)),
                                    reinterpret_cast<ImageFileHandlerRegistry*>(
                                        Ptr<State>(*md->GetStateAddRef(State::State_ImageFileHandlerRegistry)).GetPtr()));
#endif  // !MS2_GMS2
                    cinfo.pMovie = GetMovieImpl();

                    ImageCreator* pcreator =
                        Ptr<ImageCreator>(*static_cast<ImageCreator*>(md->GetStateAddRef(State::State_ImageCreator)));
                    if (pcreator)
                        img = *pcreator->LoadProtocolImage(cinfo, imgTagInfo.Url);
                    else
                        LogDebugMessage(Log_Warning, "Image resource creation failed - ImageCreator not installed");
                }
                if (!img)
                {
                    LogDebugMessage(Log_Warning, "Image '%s' wasn't created in ProcessImageTags", imgTagInfo.Url.ToCStr());
                    continue;
                }
                Render::ImageRect dimr = img->GetRect();
                imgTagInfo.pTextImageDesc->pImage = img;
                float origWidth = (float)dimr.Width(), origHeight = (float)dimr.Height();
                float screenWidth = 0, screenHeight = 0;
                if (imgTagInfo.Width)
                    screenWidth = float(imgTagInfo.Width);
                else
                    screenWidth = (float)(dimr.Width() * 20);

                if (imgTagInfo.Height)
                    screenHeight = float(imgTagInfo.Height);
                else
                    screenHeight = (float)(dimr.Height() * 20);

                float baseLineY = Render::PixelsToTwips(origHeight);
                baseLineY += imgTagInfo.VSpace;
                imgTagInfo.pTextImageDesc->ScreenWidth  = screenWidth;
                imgTagInfo.pTextImageDesc->ScreenHeight = screenHeight;
                imgTagInfo.pTextImageDesc->BaseLineY    = Render::TwipsToPixels(baseLineY);
                imgTagInfo.pTextImageDesc->Matrix.AppendTranslation(0, -imgTagInfo.pTextImageDesc->BaseLineY);
                imgTagInfo.pTextImageDesc->Matrix.AppendScaling(screenWidth / origWidth, screenHeight / origHeight);

                pDocument->SetCompleteReformatReq();
            }
            else if (resBindData.pResource->GetResourceType() == Resource::RT_SpriteDef)
            {
                // a sprite: not supported
            }
        }
    }
}
#ifndef MS2_GMS2
#pragma strict_gs_check(pop)
#endif  // !MS2_GMS2

// The state of mouse mouseIndex (the movie keeps four).
static inline const MouseState* MouseStateOf(MovieImpl* proot, unsigned mouseIndex)
{
    return mouseIndex >= 4 ? NULL : reinterpret_cast<const MouseState*>(proot->MouseState0_1260) + mouseIndex;
}

// The entity under the cursor, with a reference (TopmostEntity, the state's first member, is protected).
static inline Ptr<InteractiveObject> TopmostEntityOf(const MouseState* pms)
{
    return *reinterpret_cast<const WeakPtr<InteractiveObject>*>(pms);
}

// The mouse over the field: the URL under the cursor takes the style sheet's link formats and the hand cursor, the
// editor gets the press, the release and the moves (in the field's space), then the field's own handlers run.
// @0x1425badd0
void TextField::PropagateMouseEvent(const EventId& id)
{
    MovieImpl* proot = GetMovieImpl();
    if (!proot)
        return;
    if (id.Id == EventId::Event_MouseMove)
        DoMouseDrag();

    Ptr<InteractiveObject> ptopMostChar = TopmostEntityOf(MouseStateOf(proot, id.MouseIndex));

    // the cursor left the field (or its URL): the URL formats go back
    if ((ptopMostChar != this || id.Id == EventId::Event_RollOut) &&
        HasStyleSheet() && IsHtml() && pDocument->MayHaveUrl())
    {
        ChangeUrlFormat(Link_release, id.MouseIndex);
        ChangeUrlFormat(Link_rollout, id.MouseIndex);
    }

    if (ptopMostChar == this || (pDocument->HasEditorKit() && EditorOf(pDocument)->IsMouseCaptured()))
    {
        if (!GetVisible())
            return;
        switch (id.Id)
        {
        case EventId::Event_MouseDown:
            if (HasStyleSheet() && IsHtml() && pDocument->MayHaveUrl())
            {
                const MouseState* pms = MouseStateOf(proot, id.MouseIndex);
                Range urlRange;
                if (IsUrlUnderMouseCursor(id.MouseIndex, NULL, &urlRange) && pCSSData &&
                    pCSSData->HasASStyleSheet() && (pms->GetButtonsState() & MouseState::MouseButton_Left))
                    ChangeUrlFormat(Link_press, id.MouseIndex, &urlRange);
            }
            if (pDocument->HasEditorKit())
            {
                const MouseState* pms = MouseStateOf(proot, id.MouseIndex);
                Matrix m;
                GetWorldMatrix(&m);
                Render::PointF b(Render::PointF::NoInit);
                m.TransformByInverse(&b, Render::PointF(pms->GetLastPosition()));
                EditorOf(pDocument)->OnMouseDown(b.x, b.y, pms->GetButtonsState());
                if (!IsInPlayList())
                    AddToPlayList();
                ModifyOptimizedPlayListLocal<TextField>();
            }
            break;
        case EventId::Event_MouseUp:
        case EventId::Event_ReleaseOutside:
            if (HasStyleSheet() && IsHtml() && pDocument->MayHaveUrl())
            {
                const MouseState* pms = MouseStateOf(proot, id.MouseIndex);
                Range urlRange;
                if (IsUrlUnderMouseCursor(id.MouseIndex, NULL, &urlRange) && pCSSData &&
                    pCSSData->HasASStyleSheet() && !(pms->GetButtonsState() & MouseState::MouseButton_Left))
                    ChangeUrlFormat(Link_release, id.MouseIndex, &urlRange);
                ChangeUrlFormat(Link_release, id.MouseIndex);
            }
            if (pDocument->HasEditorKit())
            {
                const MouseState* pms = MouseStateOf(proot, id.MouseIndex);
                Matrix m;
                GetWorldMatrix(&m);
                Render::PointF b(Render::PointF::NoInit);
                m.TransformByInverse(&b, Render::PointF(pms->GetLastPosition()));
                EditorOf(pDocument)->OnMouseUp(b.x, b.y, pms->GetButtonsState());
                if (!IsInPlayList())
                    AddToPlayList();
                ModifyOptimizedPlayListLocal<TextField>();
            }
            break;
        case EventId::Event_MouseMove:
            {
                const MouseState* pms = MouseStateOf(proot, id.MouseIndex);
                if (pDocument->HasEditorKit())
                {
                    Matrix m;
                    GetWorldMatrix(&m);
                    Render::PointF lp = pms->GetLastPosition();
                    Render::PointF b(Render::PointF::NoInit);
                    m.TransformByInverse(&b, lp);
                    EditorOf(pDocument)->OnMouseMove(b.x, b.y);
                }
                if (HasStyleSheet() && IsHtml() && pDocument->MayHaveUrl())
                {
                    Range urlRange;
                    bool urlIsUnderCursor = IsUrlUnderMouseCursor(id.MouseIndex, NULL, &urlRange);
                    if (urlIsUnderCursor)
                    {
                        if (!IsUrlTheSame(id.MouseIndex, urlRange))
                        {
                            ChangeUrlFormat(Link_release, id.MouseIndex);
                            ChangeUrlFormat(Link_rollout, id.MouseIndex);
                        }
                        ChangeUrlFormat((pms->GetButtonsState() & MouseState::MouseButton_Left) ? Link_press : Link_rollover,
                                        id.MouseIndex, &urlRange);
                    }
                    else
                    {
                        ChangeUrlFormat(Link_release, id.MouseIndex);
                        ChangeUrlFormat(Link_rollout, id.MouseIndex);
                    }
                    if (urlIsUnderCursor)
                        Flags |= Flags_HandCursor;
                    else
                        Flags &= ~Flags_HandCursor;
                    proot->ChangeMouseCursorType(id.MouseIndex, GetCursorType());
                }
                else
                {
                    if (IsHtml() && pDocument->MayHaveUrl())
                    {
                        if (IsUrlUnderMouseCursor(id.MouseIndex))
                            Flags |= Flags_HandCursor;
                        else
                            Flags &= ~Flags_HandCursor;
                        proot->ChangeMouseCursorType(id.MouseIndex, GetCursorType());
                    }
                    else if ((UByte)(Flags >> 5) & 1)   // Flags_HandCursor
                    {
                        ChangeUrlFormat(Link_rollout, id.MouseIndex);
                        Flags &= ~Flags_HandCursor;
                        proot->ChangeMouseCursorType(id.MouseIndex, GetCursorType());
                    }
                }
            }
            break;
        default:
            break;
        }
    }
    OnEvent(id); // InteractiveObject::PropagateMouseEvent, inlined in the exe
}

// A link event of mouse mouseIndex on a URL of the text (the one in purlRange when the mouse is over none yet): the
// zone's press / over counts change, the AVM side hears the roll-overs and roll-outs, and when the zone's look
// changes its saved format comes back with the style sheet's a:active or a:hover style over it (on top of "a" and
// "a:link").
// @0x1425b6a40
void TextField::ChangeUrlFormat(LinkEvent event, unsigned mouseIndex, const Range* purlRange)
{
    if (!HasStyleSheet())
        return;

    const char* styleName = NULL;

    RangeData<CSSHolderBase::UrlZone>* purlZone = NULL;
    switch (event)
    {
    case Link_press:
        if (pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            if (pCSSData->MouseState[mouseIndex].HitBit)
                return; // this mouse already has hit the url
            pCSSData->MouseState[mouseIndex].HitBit = true;
            UPInt urlZoneIdx = pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            purlZone = &pCSSData->UrlZones[urlZoneIdx];
            if (purlZone->GetData().HitCount > 0)
            {
                ++purlZone->GetData().HitCount;
                return; // hit counter is not zero - do nothing
            }
        }
        else
        {
            for (unsigned i = 0, zonesNum = (unsigned)pCSSData->UrlZones.Count(); i < zonesNum; ++i)
            {
                if (pCSSData->UrlZones[i].Intersects(*purlRange))
                {
                    purlZone = &pCSSData->UrlZones[i];
                    pCSSData->MouseState[mouseIndex].UrlZoneIndex = i + 1;
                    pCSSData->MouseState[mouseIndex].HitBit = true;
                    break;
                }
            }
        }
        if (purlZone)
        {
            if (purlZone->GetData().HitCount++ == 0)
            {
                styleName = "a:active";
            }
            else
                return;
        }
        break;
    case Link_release:
        if (pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            if (!pCSSData->MouseState[mouseIndex].HitBit)
                return; // this mouse didn't hit the url
            pCSSData->MouseState[mouseIndex].HitBit = false;
            UPInt urlZoneIdx = pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            if (!pCSSData->MouseState[mouseIndex].OverBit) // if neither hit nor over left - clean up
                pCSSData->MouseState[mouseIndex].UrlZoneIndex = 0;
            purlZone = &pCSSData->UrlZones[urlZoneIdx];
            if (purlZone->GetData().HitCount > 0)
            {
                --purlZone->GetData().HitCount;
                if (purlZone->GetData().HitCount != 0)
                    return; // hit count is still bigger than zero, return
                if (purlZone->GetData().OverCount > 0)
                    styleName = "a:hover";
            }
        }
        break;
    case Link_rollover:
        if (pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            if (pCSSData->MouseState[mouseIndex].OverBit)
                return; // this mouse already has rolled over the url
            pCSSData->MouseState[mouseIndex].OverBit = true;
            UPInt urlZoneIdx = pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            purlZone = &pCSSData->UrlZones[urlZoneIdx];
            if (purlZone->GetData().OverCount > 0)
            {
                ++purlZone->GetData().OverCount;

                if (HasAvmObject()) GetAvmObjImpl()->ToAvmTextFieldBase()->OnLinkEventEx(event, (unsigned)purlZone->FirstIndex(), mouseIndex);
                return; // over counter is not zero - do nothing
            }
        }
        else
        {
            for (unsigned i = 0, zonesNum = (unsigned)pCSSData->UrlZones.Count(); i < zonesNum; ++i)
            {
                if (pCSSData->UrlZones[i].Intersects(*purlRange))
                {
                    purlZone = &pCSSData->UrlZones[i];
                    pCSSData->MouseState[mouseIndex].UrlZoneIndex = i + 1;
                    pCSSData->MouseState[mouseIndex].OverBit = true;

                    if (HasAvmObject()) GetAvmObjImpl()->ToAvmTextFieldBase()->OnLinkEventEx(event, (unsigned)purlZone->FirstIndex(), mouseIndex);
                    break;
                }
            }
        }
        if (purlZone)
        {
            if (purlZone->GetData().HitCount == 0 && purlZone->GetData().OverCount++ == 0)
            {
                styleName = "a:hover";
            }
            else
                return;
        }
        break;
    case Link_rollout:
        if (pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            if (!pCSSData->MouseState[mouseIndex].OverBit)
                return; // this mouse didn't hit the url
            pCSSData->MouseState[mouseIndex].OverBit = false;
            UPInt urlZoneIdx = pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            purlZone = &pCSSData->UrlZones[urlZoneIdx];
            if (!pCSSData->MouseState[mouseIndex].HitBit) // if neither hit nor over left - clean up
                pCSSData->MouseState[mouseIndex].UrlZoneIndex = 0;
            if (purlZone->GetData().OverCount > 0)
            {
                --purlZone->GetData().OverCount;

                if (HasAvmObject()) GetAvmObjImpl()->ToAvmTextFieldBase()->OnLinkEventEx(event, (unsigned)purlZone->FirstIndex(), mouseIndex);

                if (purlZone->GetData().OverCount != 0)
                    return; // over count is still bigger than zero, return
                if (purlZone->GetData().HitCount > 0)
                    styleName = "a:active";
            }
        }
        break;
    }

    if (purlZone && purlZone->GetData().SavedFmt)
    {
        // restore originally saved format
        UPInt stPos = (UPInt)purlZone->FirstIndex();
        UPInt enPos = (UPInt)purlZone->NextIndex();
        pDocument->RemoveText(stPos, enPos);
        pDocument->GetStyledText()->InsertStyledText(*purlZone->GetData().SavedFmt.GetPtr(), stPos);
    }

    if (styleName)
    {
        // now need to apply a:hover style from CSS, combined with "a:link" and "a" ones
        const Render::Text::Style* pstyle =
            pCSSData->GetTextStyleManager()->GetStyle(Render::Text::StyleManagerBase::CSS_Tag, styleName);
        if (pstyle && purlZone)
        {
            const Render::Text::Style* pAstyle =
                pCSSData->GetTextStyleManager()->GetStyle(Render::Text::StyleManagerBase::CSS_Tag, "a");

            const Render::Text::Style* pALinkStyle =
                pCSSData->GetTextStyleManager()->GetStyle(Render::Text::StyleManagerBase::CSS_Tag, "a:link");

            Render::Text::TextFormat fmt(Memory::GetHeapByAddress(this));
            if (pAstyle)
                fmt = fmt.Merge(pAstyle->mTextFormat);
            if (pALinkStyle)
                fmt = fmt.Merge(pALinkStyle->mTextFormat);
            fmt = fmt.Merge(pstyle->mTextFormat);

            // save current formatting data first
            UPInt stPos = (UPInt)purlZone->FirstIndex(), endPos = (UPInt)purlZone->NextIndex();

            pDocument->SetTextFormat(fmt, stPos, endPos);
        }
    }
}

}} // namespace Scaleform::GFx

namespace Scaleform { namespace Render {

// @0x1425b57e0
TreeText::Filter::Filter()
{
    Type = Filter_Unknown;
    InitByDefaultValues();
}

}} // namespace Scaleform::Render

// The text field's style sheet data (AS2 / AS3 TextField.styleSheet); out of line in the exe.
// @0x1425b7e60
Scaleform::UPInt FUN_1425b7e60(Scaleform::UPInt textField)
{
    return Scaleform::UPInt(reinterpret_cast<const Scaleform::GFx::TextField*>(textField)->GetCSSData());
}

// TextField::ClearRestrict, by its address for sfr_as3_13: drops the editor's restrict set (no editor, nothing).
// @0x1425b7280
void FUN_1425b7280(void* ptf)
{
    Scaleform::Render::Text::DocView* pdoc = static_cast<Scaleform::GFx::TextField*>(ptf)->GetDocument();
    if (Scaleform::GFx::Text::EditorKit* peditor = static_cast<Scaleform::GFx::Text::EditorKit*>(pdoc->GetEditorKit()))
        peditor->ClearRestrict();
}

namespace Scaleform { namespace GFx {

}} // namespace Scaleform::GFx
