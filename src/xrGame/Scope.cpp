#include "pch_script.h"
#include "Scope.h"
#include "Silencer.h"
#include "GrenadeLauncher.h"

CScope::CScope	()
{
}

CScope::~CScope	() 
{
}

using namespace luabind;

#pragma optimize("s",on)
void CScope::script_register	(lua_State *L)
{
	module(L)
[
class_<CScope,CGameObject>("CScope")
			.def(constructor<>())
];
module(L)
[
class_<CSilencer,CGameObject>("CSilencer")
			.def(constructor<>())
];
module(L)
[
class_<CGrenadeLauncher,CGameObject>("CGrenadeLauncher")
			.def(constructor<>())
];

}
