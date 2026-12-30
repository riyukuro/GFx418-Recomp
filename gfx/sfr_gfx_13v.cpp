// Recovered from MapleStory2.exe KMS2_DEV x64 (2022-04-13). The dynamic initialisers of one Video add-on obj that the
// exe links from VS2008: the member pointers of the video AS3 natives and the Matrix3x4/Matrix4x4 identities. Split off
// sfr_gfx_13 because cl 15 copies the member-pointer temporaries as two qwords as the exe does and keeps the identity
// stores inline. Keep it C++03 (MS2-TOOLSET: vc9v).
// MS2-UNIT: sfr_gfx_13v
// MS2-TOOLSET: vc9v
// MS2-FLAGS: scaleform
// MS2-RANGE: 0x142c98bb0-0x142c98f03 .text$mn
// MS2-RANGE: 0x142c98f10-0x142c99d55 .text$mn
// MS2-RANGE: 0x142c99d60-0x142c99f93 .text$mn
#include "../include/render/render_matrix2x4.h"
#include "../include/render/render_matrix4x4.h"
#include <new>

// The video AS3 natives' member-pointer statics: one 16-byte (multiple-inheritance) member pointer per native, each
// built (exe 0x143b27438..0x143b27798, set by one initialiser each). The natives'
// class is not recovered; each holds the code pointer of the free native (sfr_video_02) with a zero adjustor.
#pragma pointers_to_members(full_generality, multiple_inheritance)
class VideoNativesOwner;
namespace Scaleform { namespace GFx { namespace AS3 { class Object; class Value; }}}
// the natives themselves (sfr_video_02)
void FUN_140012d90(void*, double*);
void FUN_140012da0(void*, bool*);
void FUN_140012db0(void*, double*);
void FUN_140012dc0(void*, double*);
void FUN_140012dd0(void*, double*);
void FUN_140012df0(void*, double*);
void FUN_1400141b0(Scaleform::GFx::AS3::Object*);
void FUN_1400141d0(void*, const void*, double);
void FUN_1400141f0(Scaleform::GFx::AS3::Object*);
void FUN_140014210(Scaleform::GFx::AS3::Object*);
void FUN_140014230(Scaleform::GFx::AS3::Object*);
void FUN_140014250(Scaleform::GFx::AS3::Object*);
void FUN_140014270(void*, double*);
void FUN_1400142a0(Scaleform::GFx::AS3::Object*);
void FUN_1400142c0(Scaleform::GFx::AS3::Object*);
void FUN_140014340(void*, double*);
void FUN_1400143c0(Scaleform::GFx::AS3::Object*);
void FUN_1400143e0(Scaleform::GFx::AS3::Object*);
void FUN_140014400(void*, void*, char);
void FUN_140014440(void*);
void FUN_140014460(void*, void*, int, const Scaleform::GFx::AS3::Value*);
void FUN_140014580(Scaleform::GFx::AS3::Object*);
void FUN_1400145a0(Scaleform::GFx::AS3::Object*);
void FUN_1400145c0(Scaleform::GFx::AS3::Object*);
void FUN_1400145e0(Scaleform::GFx::AS3::Object*);
void FUN_140014600(void*);
void FUN_140014620(Scaleform::GFx::AS3::Object*, const void*, double);
void FUN_140014640(Scaleform::GFx::AS3::Object*);
void FUN_140014660(Scaleform::GFx::AS3::Object*);
void FUN_140014680(void*);
void FUN_1400146a0(void*, const void*, bool);
void FUN_1400146c0(void*, double*);
void FUN_1400146f0(void*, const void*, double);
void FUN_140014700(void*, const void*, double);
void FUN_140014710(void*, const void*, double);
void FUN_140014730(void*, void*, double);
void FUN_1400147d0(void*, const void*, double);
void FUN_1400147f0(void*, const void*, double);
void FUN_140014810(void*, const void*, double);
void FUN_140014b50(Scaleform::GFx::AS3::Object*);
void FUN_140017f20(void*, void*, void*);
void FUN_1400192e0(void*, unsigned __int64*);
void FUN_140019470(void*, unsigned __int64*);
void FUN_140019660(void*, unsigned __int64*);
void FUN_14001a060(void*, int*);
void FUN_14001a070(void*, int*);
void FUN_14001a330(void*, unsigned*);
void FUN_14001a360(void*, void*, unsigned);
void FUN_14001a390(void*, unsigned char*);
void FUN_14001a3c0(void*, void*, unsigned char);
void FUN_14001a3f0(Scaleform::GFx::AS3::Object*);
void FUN_14001a410(void*, void*, void*);
void FUN_14001a460(void*);
namespace Scaleform { namespace GFx { namespace AS2 {
void FUN_1400142e0(void*, void*, void*);
void FUN_140014770(void*, void*, void*);
}}}
typedef void (VideoNativesOwner::*NativePmf)();
// a member pointer to a free native: code pointer and a zero adjustor
struct NativePmfBits { void* fn; int adjust; };
template <class F> static __forceinline NativePmf MakeNativePmf(F fn)
{
    NativePmfBits bits = { reinterpret_cast<void*>(fn), 0 };
    return *reinterpret_cast<const NativePmf*>(&bits);
}

#ifndef MS2_GMS2
static NativePmf s_pmf_143b274d8 = MakeNativePmf(&FUN_1400141b0);
static NativePmf s_pmf_143b27518 = MakeNativePmf(&FUN_140012d90);
static NativePmf s_pmf_143b276a8 = MakeNativePmf(&FUN_1400141d0);
static NativePmf s_pmf_143b27698 = MakeNativePmf(&FUN_1400141f0);
static NativePmf s_pmf_143b27458 = MakeNativePmf(&FUN_140014210);
static NativePmf s_pmf_143b27478 = MakeNativePmf(&FUN_140014230);
static NativePmf s_pmf_143b276c8 = MakeNativePmf(&FUN_140014250);
static NativePmf s_pmf_143b27528 = MakeNativePmf(&FUN_1400192e0);
static NativePmf s_pmf_143b27678 = MakeNativePmf(&FUN_140017f20);
static NativePmf s_pmf_143b274f8 = MakeNativePmf(&FUN_140014270);
static NativePmf s_pmf_143b27448 = MakeNativePmf(&FUN_1400142a0);
static NativePmf s_pmf_143b274c8 = MakeNativePmf(&FUN_1400142c0);
static NativePmf s_pmf_143b27548 = MakeNativePmf(&FUN_140019470);
static NativePmf s_pmf_143b27708 = MakeNativePmf(&Scaleform::GFx::AS2::FUN_1400142e0);
static NativePmf s_pmf_143b274b8 = MakeNativePmf(&FUN_140014340);
static NativePmf s_pmf_143b275f8 = MakeNativePmf(&FUN_1400143c0);
static NativePmf s_pmf_143b27488 = MakeNativePmf(&FUN_1400143e0);
static NativePmf s_pmf_143b27628 = MakeNativePmf(&FUN_140014400);
static NativePmf s_pmf_143b27558 = MakeNativePmf(&FUN_140014440);
static NativePmf s_pmf_143b276f8 = MakeNativePmf(&FUN_140014460);
static NativePmf s_pmf_143b276d8 = MakeNativePmf(&FUN_140014580);
static NativePmf s_pmf_143b27648 = MakeNativePmf(&FUN_1400145a0);
static NativePmf s_pmf_143b27538 = MakeNativePmf(&FUN_1400145c0);
static NativePmf s_pmf_143b27618 = MakeNativePmf(&FUN_1400145e0);
static NativePmf s_pmf_143b27498 = MakeNativePmf(&FUN_140014600);
static NativePmf s_pmf_143b27688 = MakeNativePmf(&FUN_140014620);
static NativePmf s_pmf_143b274a8 = MakeNativePmf(&FUN_140014640);
static NativePmf s_pmf_143b27598 = MakeNativePmf(&FUN_140014660);
static NativePmf s_pmf_143b275d8 = MakeNativePmf(&FUN_140014680);
static NativePmf s_pmf_143b276e8 = MakeNativePmf(&FUN_140012da0);
static NativePmf s_pmf_143b276b8 = MakeNativePmf(&FUN_1400146a0);
static NativePmf s_pmf_143b27578 = MakeNativePmf(&FUN_1400146c0);
static NativePmf s_pmf_143b27568 = MakeNativePmf(&FUN_140012db0);
static NativePmf s_pmf_143b275c8 = MakeNativePmf(&FUN_1400146f0);
static NativePmf s_pmf_143b27468 = MakeNativePmf(&FUN_140012dc0);
static NativePmf s_pmf_143b275a8 = MakeNativePmf(&FUN_140014700);
static NativePmf s_pmf_143b27508 = MakeNativePmf(&FUN_140012dd0);
static NativePmf s_pmf_143b27658 = MakeNativePmf(&FUN_140014710);
static NativePmf s_pmf_143b274e8 = MakeNativePmf(&FUN_140012df0);
static NativePmf s_pmf_143b27438 = MakeNativePmf(&FUN_140014730);
static NativePmf s_pmf_143b275e8 = MakeNativePmf(&FUN_140019660);
static NativePmf s_pmf_143b27638 = MakeNativePmf(&Scaleform::GFx::AS2::FUN_140014770);
static NativePmf s_pmf_143b275b8 = MakeNativePmf(&FUN_1400147d0);
static NativePmf s_pmf_143b27608 = MakeNativePmf(&FUN_1400147f0);
static NativePmf s_pmf_143b27588 = MakeNativePmf(&FUN_140014810);
static NativePmf s_pmf_143b27668 = MakeNativePmf(&FUN_140014b50);
namespace Scaleform { namespace Render {
// this unit's dynamic initialisers of the identity matrices construct Matrix3x4<float>::Identity / Matrix4x4<float>::Identity
// (0x143aee540 / 0x143aee570) in place: the matrices themselves are the template statics, so each initialiser is an empty object
// (no second matrix storage at those addresses)
struct Identity3x4Init { Identity3x4Init() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); } };
struct Identity4x4Init { Identity4x4Init() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); } };
Identity3x4Init g_identity3x4;   // 0x142c99a90
Identity4x4Init g_identity4x4;   // 0x142c99ad0
// The other Video add-on objs' copies of these two initialisers. Each obj that uses the SDK's template statics
// (Render_Matrix3x4.h / Render_Matrix4x4.h: template<typename T> Matrix3x4<T> Matrix3x4<T>::Identity;) emits its own
// internal initialiser in .text$di. Its .CRT$XCU entry is associative to the statics' COMDAT, so the linker keeps one
// entry (0x140105130 / 0x140105150) and none of these is ever called: they are left for the exe's layout only.
// @0x142c98bb0
void FUN_142c98bb0() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c98bf0
void FUN_142c98bf0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
// @0x142c98c40
void FUN_142c98c40() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c98c80
void FUN_142c98c80() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
// @0x142c98cd0
void FUN_142c98cd0() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c98d10
void FUN_142c98d10() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
// @0x142c98d60
void FUN_142c98d60() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c98da0
void FUN_142c98da0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
// @0x142c98df0
void FUN_142c98df0() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c98e30
void FUN_142c98e30() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
// @0x142c98e80
void FUN_142c98e80() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c98ec0
void FUN_142c98ec0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
// @0x142c99d60
void FUN_142c99d60() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c99da0
void FUN_142c99da0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
// @0x142c99df0
void FUN_142c99df0() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c99e30
void FUN_142c99e30() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
// @0x142c99e80
void FUN_142c99e80() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c99ec0
void FUN_142c99ec0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
// @0x142c99f10
void FUN_142c99f10() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
// @0x142c99f50
void FUN_142c99f50() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
}}
static NativePmf s_pmf_143b27798 = MakeNativePmf(&FUN_14001a330);
static NativePmf s_pmf_143b27778 = MakeNativePmf(&FUN_14001a360);
static NativePmf s_pmf_143b27758 = MakeNativePmf(&FUN_14001a390);
static NativePmf s_pmf_143b27728 = MakeNativePmf(&FUN_14001a3c0);
static NativePmf s_pmf_143b27738 = MakeNativePmf(&FUN_14001a060);
static NativePmf s_pmf_143b27748 = MakeNativePmf(&FUN_14001a070);
static NativePmf s_pmf_143b27768 = MakeNativePmf(&FUN_14001a3f0);
static NativePmf s_pmf_143b27718 = MakeNativePmf(&FUN_14001a410);
static NativePmf s_pmf_143b27788 = MakeNativePmf(&FUN_14001a460);
#else   // MS2_GMS2
// the video units call through these member pointers
NativePmf s_pmf_143b274d8 = MakeNativePmf(&FUN_1400141b0);
NativePmf s_pmf_143b27518 = MakeNativePmf(&FUN_140012d90);
NativePmf s_pmf_143b276a8 = MakeNativePmf(&FUN_1400141d0);
NativePmf s_pmf_143b27698 = MakeNativePmf(&FUN_1400141f0);
NativePmf s_pmf_143b27458 = MakeNativePmf(&FUN_140014210);
NativePmf s_pmf_143b27478 = MakeNativePmf(&FUN_140014230);
NativePmf s_pmf_143b276c8 = MakeNativePmf(&FUN_140014250);
NativePmf s_pmf_143b27528 = MakeNativePmf(&FUN_1400192e0);
NativePmf s_pmf_143b27678 = MakeNativePmf(&FUN_140017f20);
NativePmf s_pmf_143b274f8 = MakeNativePmf(&FUN_140014270);
NativePmf s_pmf_143b27448 = MakeNativePmf(&FUN_1400142a0);
NativePmf s_pmf_143b274c8 = MakeNativePmf(&FUN_1400142c0);
NativePmf s_pmf_143b27548 = MakeNativePmf(&FUN_140019470);
NativePmf s_pmf_143b27708 = MakeNativePmf(&Scaleform::GFx::AS2::FUN_1400142e0);
NativePmf s_pmf_143b274b8 = MakeNativePmf(&FUN_140014340);
NativePmf s_pmf_143b275f8 = MakeNativePmf(&FUN_1400143c0);
NativePmf s_pmf_143b27488 = MakeNativePmf(&FUN_1400143e0);
NativePmf s_pmf_143b27628 = MakeNativePmf(&FUN_140014400);
NativePmf s_pmf_143b27558 = MakeNativePmf(&FUN_140014440);
NativePmf s_pmf_143b276f8 = MakeNativePmf(&FUN_140014460);
NativePmf s_pmf_143b276d8 = MakeNativePmf(&FUN_140014580);
NativePmf s_pmf_143b27648 = MakeNativePmf(&FUN_1400145a0);
NativePmf s_pmf_143b27538 = MakeNativePmf(&FUN_1400145c0);
NativePmf s_pmf_143b27618 = MakeNativePmf(&FUN_1400145e0);
NativePmf s_pmf_143b27498 = MakeNativePmf(&FUN_140014600);
NativePmf s_pmf_143b27688 = MakeNativePmf(&FUN_140014620);
NativePmf s_pmf_143b274a8 = MakeNativePmf(&FUN_140014640);
NativePmf s_pmf_143b27598 = MakeNativePmf(&FUN_140014660);
NativePmf s_pmf_143b275d8 = MakeNativePmf(&FUN_140014680);
NativePmf s_pmf_143b276e8 = MakeNativePmf(&FUN_140012da0);
NativePmf s_pmf_143b276b8 = MakeNativePmf(&FUN_1400146a0);
NativePmf s_pmf_143b27578 = MakeNativePmf(&FUN_1400146c0);
NativePmf s_pmf_143b27568 = MakeNativePmf(&FUN_140012db0);
NativePmf s_pmf_143b275c8 = MakeNativePmf(&FUN_1400146f0);
NativePmf s_pmf_143b27468 = MakeNativePmf(&FUN_140012dc0);
NativePmf s_pmf_143b275a8 = MakeNativePmf(&FUN_140014700);
NativePmf s_pmf_143b27508 = MakeNativePmf(&FUN_140012dd0);
NativePmf s_pmf_143b27658 = MakeNativePmf(&FUN_140014710);
NativePmf s_pmf_143b274e8 = MakeNativePmf(&FUN_140012df0);
NativePmf s_pmf_143b27438 = MakeNativePmf(&FUN_140014730);
NativePmf s_pmf_143b275e8 = MakeNativePmf(&FUN_140019660);
NativePmf s_pmf_143b27638 = MakeNativePmf(&Scaleform::GFx::AS2::FUN_140014770);
NativePmf s_pmf_143b275b8 = MakeNativePmf(&FUN_1400147d0);
NativePmf s_pmf_143b27608 = MakeNativePmf(&FUN_1400147f0);
NativePmf s_pmf_143b27588 = MakeNativePmf(&FUN_140014810);
NativePmf s_pmf_143b27668 = MakeNativePmf(&FUN_140014b50);
namespace Scaleform { namespace Render {
struct Identity3x4Init { Identity3x4Init() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); } };
struct Identity4x4Init { Identity4x4Init() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); } };
Identity3x4Init g_identity3x4;   // 0x142c99a90
Identity4x4Init g_identity4x4;   // 0x142c99ad0
void FUN_142c98bb0() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c98bf0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
void FUN_142c98c40() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c98c80() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
void FUN_142c98cd0() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c98d10() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
void FUN_142c98d60() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c98da0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
void FUN_142c98df0() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c98e30() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
void FUN_142c98e80() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c98ec0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
void FUN_142c99d60() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c99da0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
void FUN_142c99df0() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c99e30() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
void FUN_142c99e80() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c99ec0() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
void FUN_142c99f10() { new (&Matrix3x4<float>::Identity) Matrix3x4<float>(); }
void FUN_142c99f50() { new (&Matrix4x4<float>::Identity) Matrix4x4<float>(); }
}}
NativePmf s_pmf_143b27798 = MakeNativePmf(&FUN_14001a330);
NativePmf s_pmf_143b27778 = MakeNativePmf(&FUN_14001a360);
NativePmf s_pmf_143b27758 = MakeNativePmf(&FUN_14001a390);
NativePmf s_pmf_143b27728 = MakeNativePmf(&FUN_14001a3c0);
NativePmf s_pmf_143b27738 = MakeNativePmf(&FUN_14001a060);
NativePmf s_pmf_143b27748 = MakeNativePmf(&FUN_14001a070);
NativePmf s_pmf_143b27768 = MakeNativePmf(&FUN_14001a3f0);
NativePmf s_pmf_143b27718 = MakeNativePmf(&FUN_14001a410);
NativePmf s_pmf_143b27788 = MakeNativePmf(&FUN_14001a460);
#endif  // !MS2_GMS2

// MS2-PIN: ??__Es_pmf_143b274d8@@YAXXZ 0x142c98f10
// MS2-PIN: ??__Es_pmf_143b27518@@YAXXZ 0x142c98f50
// MS2-PIN: ??__Es_pmf_143b276a8@@YAXXZ 0x142c98f90
// MS2-PIN: ??__Es_pmf_143b27698@@YAXXZ 0x142c98fd0
// MS2-PIN: ??__Es_pmf_143b27458@@YAXXZ 0x142c99010
// MS2-PIN: ??__Es_pmf_143b27478@@YAXXZ 0x142c99050
// MS2-PIN: ??__Es_pmf_143b276c8@@YAXXZ 0x142c99090
// MS2-PIN: ??__Es_pmf_143b27528@@YAXXZ 0x142c990d0
// MS2-PIN: ??__Es_pmf_143b27678@@YAXXZ 0x142c99110
// MS2-PIN: ??__Es_pmf_143b274f8@@YAXXZ 0x142c99150
// MS2-PIN: ??__Es_pmf_143b27448@@YAXXZ 0x142c99190
// MS2-PIN: ??__Es_pmf_143b274c8@@YAXXZ 0x142c991d0
// MS2-PIN: ??__Es_pmf_143b27548@@YAXXZ 0x142c99210
// MS2-PIN: ??__Es_pmf_143b27708@@YAXXZ 0x142c99250
// MS2-PIN: ??__Es_pmf_143b274b8@@YAXXZ 0x142c99290
// MS2-PIN: ??__Es_pmf_143b275f8@@YAXXZ 0x142c992d0
// MS2-PIN: ??__Es_pmf_143b27488@@YAXXZ 0x142c99310
// MS2-PIN: ??__Es_pmf_143b27628@@YAXXZ 0x142c99350
// MS2-PIN: ??__Es_pmf_143b27558@@YAXXZ 0x142c99390
// MS2-PIN: ??__Es_pmf_143b276f8@@YAXXZ 0x142c993d0
// MS2-PIN: ??__Es_pmf_143b276d8@@YAXXZ 0x142c99410
// MS2-PIN: ??__Es_pmf_143b27648@@YAXXZ 0x142c99450
// MS2-PIN: ??__Es_pmf_143b27538@@YAXXZ 0x142c99490
// MS2-PIN: ??__Es_pmf_143b27618@@YAXXZ 0x142c994d0
// MS2-PIN: ??__Es_pmf_143b27498@@YAXXZ 0x142c99510
// MS2-PIN: ??__Es_pmf_143b27688@@YAXXZ 0x142c99550
// MS2-PIN: ??__Es_pmf_143b274a8@@YAXXZ 0x142c99590
// MS2-PIN: ??__Es_pmf_143b27598@@YAXXZ 0x142c995d0
// MS2-PIN: ??__Es_pmf_143b275d8@@YAXXZ 0x142c99610
// MS2-PIN: ??__Es_pmf_143b276e8@@YAXXZ 0x142c99650
// MS2-PIN: ??__Es_pmf_143b276b8@@YAXXZ 0x142c99690
// MS2-PIN: ??__Es_pmf_143b27578@@YAXXZ 0x142c996d0
// MS2-PIN: ??__Es_pmf_143b27568@@YAXXZ 0x142c99710
// MS2-PIN: ??__Es_pmf_143b275c8@@YAXXZ 0x142c99750
// MS2-PIN: ??__Es_pmf_143b27468@@YAXXZ 0x142c99790
// MS2-PIN: ??__Es_pmf_143b275a8@@YAXXZ 0x142c997d0
// MS2-PIN: ??__Es_pmf_143b27508@@YAXXZ 0x142c99810
// MS2-PIN: ??__Es_pmf_143b27658@@YAXXZ 0x142c99850
// MS2-PIN: ??__Es_pmf_143b274e8@@YAXXZ 0x142c99890
// MS2-PIN: ??__Es_pmf_143b27438@@YAXXZ 0x142c998d0
// MS2-PIN: ??__Es_pmf_143b275e8@@YAXXZ 0x142c99910
// MS2-PIN: ??__Es_pmf_143b27638@@YAXXZ 0x142c99950
// MS2-PIN: ??__Es_pmf_143b275b8@@YAXXZ 0x142c99990
// MS2-PIN: ??__Es_pmf_143b27608@@YAXXZ 0x142c999d0
// MS2-PIN: ??__Es_pmf_143b27588@@YAXXZ 0x142c99a10
// MS2-PIN: ??__Es_pmf_143b27668@@YAXXZ 0x142c99a50
// MS2-PIN: ??__Es_pmf_143b27798@@YAXXZ 0x142c99b20
// MS2-PIN: ??__Es_pmf_143b27778@@YAXXZ 0x142c99b60
// MS2-PIN: ??__Es_pmf_143b27758@@YAXXZ 0x142c99ba0
// MS2-PIN: ??__Es_pmf_143b27728@@YAXXZ 0x142c99be0
// MS2-PIN: ??__Es_pmf_143b27738@@YAXXZ 0x142c99c20
// MS2-PIN: ??__Es_pmf_143b27748@@YAXXZ 0x142c99c60
// MS2-PIN: ??__Es_pmf_143b27768@@YAXXZ 0x142c99ca0
// MS2-PIN: ??__Es_pmf_143b27718@@YAXXZ 0x142c99ce0
// MS2-PIN: ??__Es_pmf_143b27788@@YAXXZ 0x142c99d20
// MS2-PIN: ??__Eg_identity3x4@Render@Scaleform@@YAXXZ 0x142c99a90
// MS2-PIN: ??__Eg_identity4x4@Render@Scaleform@@YAXXZ 0x142c99ad0

#ifndef MS2_GMS2
#ifndef MS2_HOOK_DLL
// MS2: boot tag 92: the natives read each member pointer through the exe-address global DAT_<va> (data_cri / stubs),
// which these statics never filled: mirror the code pointer of each (all adjustors are 0) after they are built.
extern void* DAT_143b274d8;
extern void* DAT_143b27518;
extern void* DAT_143b276a8;
extern void* DAT_143b27698;
extern void* DAT_143b27458;
extern void* DAT_143b27478;
extern void* DAT_143b276c8;
extern void* DAT_143b27528;
extern void* DAT_143b27678;
extern void* DAT_143b274f8;
extern void* DAT_143b27448;
extern void* DAT_143b274c8;
extern void* DAT_143b27548;
extern void* DAT_143b27708;
extern void* DAT_143b274b8;
extern void* DAT_143b275f8;
extern void* DAT_143b27488;
extern void* DAT_143b27628;
extern void* DAT_143b27558;
extern void* DAT_143b276f8;
extern void* DAT_143b276d8;
extern void* DAT_143b27648;
extern void* DAT_143b27538;
extern void* DAT_143b27618;
extern void* DAT_143b27498;
extern void* DAT_143b27688;
extern void* DAT_143b274a8;
extern void* DAT_143b27598;
extern void* DAT_143b275d8;
extern void* DAT_143b276e8;
extern void* DAT_143b276b8;
extern void* DAT_143b27578;
extern void* DAT_143b27568;
extern void* DAT_143b275c8;
extern void* DAT_143b27468;
extern void* DAT_143b275a8;
extern void* DAT_143b27508;
extern void* DAT_143b27658;
extern void* DAT_143b274e8;
extern void* DAT_143b27438;
extern void* DAT_143b275e8;
extern void* DAT_143b27638;
extern void* DAT_143b275b8;
extern void* DAT_143b27608;
extern void* DAT_143b27588;
extern void* DAT_143b27668;
extern void* DAT_143b27798;
extern void* DAT_143b27778;
extern void* DAT_143b27758;
extern void* DAT_143b27728;
extern void* DAT_143b27738;
extern void* DAT_143b27748;
extern void* DAT_143b27768;
extern void* DAT_143b27718;
extern void* DAT_143b27788;
static struct PmfMirror { PmfMirror() {
    DAT_143b274d8 = *reinterpret_cast<void* const*>(&s_pmf_143b274d8);
    DAT_143b27518 = *reinterpret_cast<void* const*>(&s_pmf_143b27518);
    DAT_143b276a8 = *reinterpret_cast<void* const*>(&s_pmf_143b276a8);
    DAT_143b27698 = *reinterpret_cast<void* const*>(&s_pmf_143b27698);
    DAT_143b27458 = *reinterpret_cast<void* const*>(&s_pmf_143b27458);
    DAT_143b27478 = *reinterpret_cast<void* const*>(&s_pmf_143b27478);
    DAT_143b276c8 = *reinterpret_cast<void* const*>(&s_pmf_143b276c8);
    DAT_143b27528 = *reinterpret_cast<void* const*>(&s_pmf_143b27528);
    DAT_143b27678 = *reinterpret_cast<void* const*>(&s_pmf_143b27678);
    DAT_143b274f8 = *reinterpret_cast<void* const*>(&s_pmf_143b274f8);
    DAT_143b27448 = *reinterpret_cast<void* const*>(&s_pmf_143b27448);
    DAT_143b274c8 = *reinterpret_cast<void* const*>(&s_pmf_143b274c8);
    DAT_143b27548 = *reinterpret_cast<void* const*>(&s_pmf_143b27548);
    DAT_143b27708 = *reinterpret_cast<void* const*>(&s_pmf_143b27708);
    DAT_143b274b8 = *reinterpret_cast<void* const*>(&s_pmf_143b274b8);
    DAT_143b275f8 = *reinterpret_cast<void* const*>(&s_pmf_143b275f8);
    DAT_143b27488 = *reinterpret_cast<void* const*>(&s_pmf_143b27488);
    DAT_143b27628 = *reinterpret_cast<void* const*>(&s_pmf_143b27628);
    DAT_143b27558 = *reinterpret_cast<void* const*>(&s_pmf_143b27558);
    DAT_143b276f8 = *reinterpret_cast<void* const*>(&s_pmf_143b276f8);
    DAT_143b276d8 = *reinterpret_cast<void* const*>(&s_pmf_143b276d8);
    DAT_143b27648 = *reinterpret_cast<void* const*>(&s_pmf_143b27648);
    DAT_143b27538 = *reinterpret_cast<void* const*>(&s_pmf_143b27538);
    DAT_143b27618 = *reinterpret_cast<void* const*>(&s_pmf_143b27618);
    DAT_143b27498 = *reinterpret_cast<void* const*>(&s_pmf_143b27498);
    DAT_143b27688 = *reinterpret_cast<void* const*>(&s_pmf_143b27688);
    DAT_143b274a8 = *reinterpret_cast<void* const*>(&s_pmf_143b274a8);
    DAT_143b27598 = *reinterpret_cast<void* const*>(&s_pmf_143b27598);
    DAT_143b275d8 = *reinterpret_cast<void* const*>(&s_pmf_143b275d8);
    DAT_143b276e8 = *reinterpret_cast<void* const*>(&s_pmf_143b276e8);
    DAT_143b276b8 = *reinterpret_cast<void* const*>(&s_pmf_143b276b8);
    DAT_143b27578 = *reinterpret_cast<void* const*>(&s_pmf_143b27578);
    DAT_143b27568 = *reinterpret_cast<void* const*>(&s_pmf_143b27568);
    DAT_143b275c8 = *reinterpret_cast<void* const*>(&s_pmf_143b275c8);
    DAT_143b27468 = *reinterpret_cast<void* const*>(&s_pmf_143b27468);
    DAT_143b275a8 = *reinterpret_cast<void* const*>(&s_pmf_143b275a8);
    DAT_143b27508 = *reinterpret_cast<void* const*>(&s_pmf_143b27508);
    DAT_143b27658 = *reinterpret_cast<void* const*>(&s_pmf_143b27658);
    DAT_143b274e8 = *reinterpret_cast<void* const*>(&s_pmf_143b274e8);
    DAT_143b27438 = *reinterpret_cast<void* const*>(&s_pmf_143b27438);
    DAT_143b275e8 = *reinterpret_cast<void* const*>(&s_pmf_143b275e8);
    DAT_143b27638 = *reinterpret_cast<void* const*>(&s_pmf_143b27638);
    DAT_143b275b8 = *reinterpret_cast<void* const*>(&s_pmf_143b275b8);
    DAT_143b27608 = *reinterpret_cast<void* const*>(&s_pmf_143b27608);
    DAT_143b27588 = *reinterpret_cast<void* const*>(&s_pmf_143b27588);
    DAT_143b27668 = *reinterpret_cast<void* const*>(&s_pmf_143b27668);
    DAT_143b27798 = *reinterpret_cast<void* const*>(&s_pmf_143b27798);
    DAT_143b27778 = *reinterpret_cast<void* const*>(&s_pmf_143b27778);
    DAT_143b27758 = *reinterpret_cast<void* const*>(&s_pmf_143b27758);
    DAT_143b27728 = *reinterpret_cast<void* const*>(&s_pmf_143b27728);
    DAT_143b27738 = *reinterpret_cast<void* const*>(&s_pmf_143b27738);
    DAT_143b27748 = *reinterpret_cast<void* const*>(&s_pmf_143b27748);
    DAT_143b27768 = *reinterpret_cast<void* const*>(&s_pmf_143b27768);
    DAT_143b27718 = *reinterpret_cast<void* const*>(&s_pmf_143b27718);
    DAT_143b27788 = *reinterpret_cast<void* const*>(&s_pmf_143b27788);
} } s_pmfMirror;
#endif
#endif  // !MS2_GMS2
