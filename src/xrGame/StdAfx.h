#pragma once

#pragma warning(push)
#pragma warning(disable:4995)
#include "../xrEngine/stdafx.h"
#include "DPlay/dplay8.h"
#pragma warning(pop)
// Release builds disable C++ exceptions by design (see xrCore.h); the
// try/catch wrappers in script code are compiled out there, so C4530
// ("specify /EHsc") must not fire for them. xrCore.h disables it, but its
// push/pop ends that state before the TU body - restore it here.
#if !XRAY_EXCEPTIONS
#pragma warning(disable:4530)
#endif
//#pragma warning(default:4995)
#pragma warning( 4 : 4018 )
#pragma warning( 4 : 4244 )
#pragma warning(disable:4505)

#pragma warning(disable:4251)
#pragma warning(disable:4127)
#pragma warning(disable:4100)
#pragma warning(disable:4201)

//AVO: print, don't fail
#include "../build_config_defines.h"
#ifdef NON_FATAL_VERIFY
#	define	THROW					VERIFY
#	define	THROW2					VERIFY2
#	define	THROW3					VERIFY3
#elif XRAY_EXCEPTIONS
#	define	THROW(expr)				do {if (!(expr)) {string4096	assertion_info; ::Debug.gather_info(_TRE(#expr),   0,   0,0,DEBUG_INFO,assertion_info); throw assertion_info;}} while(0)
#	define	THROW2(expr,msg0)		do {if (!(expr)) {string4096	assertion_info; ::Debug.gather_info(_TRE(#expr),msg0,   0,0,DEBUG_INFO,assertion_info); throw assertion_info;}} while(0)
#	define	THROW3(expr,msg0,msg1)	do {if (!(expr)) {string4096	assertion_info; ::Debug.gather_info(_TRE(#expr),msg0,msg1,0,DEBUG_INFO,assertion_info); throw assertion_info;}} while(0)
#else
#	define	THROW					VERIFY
#	define	THROW2					VERIFY2
#	define	THROW3					VERIFY3
#endif

#include "../xrEngine/gamefont.h"
#include "../xrEngine/xr_object.h"
#include "../xrEngine/igame_level.h"
#include "../xrphysics/xrphysics.h"
#include "smart_cast.h"