#include "pch_script.h"
#include "f1.h"
#include "WeaponAmmo.h"
#include "Medkit.h"
#include "Antirad.h"
#include "FoodItem.h"
#include "BottleItem.h"
#include "ExplosiveItem.h"
#include "InventoryBox.h"

CF1::CF1(void) {
}

CF1::~CF1(void) {
}

using namespace luabind;

#pragma optimize("s",on)
void CF1::script_register	(lua_State *L)
{
	module(L)
[
class_<CF1,CGameObject>("CF1")
			.def(constructor<>())
];
module(L)
[
//new 14.10.08 peacemaker
		class_<CWeaponAmmo,CGameObject>("CWeaponAmmo")
			.def(constructor<>())
];
module(L)
[
class_<CMedkit,CGameObject>("CMedkit")
			.def(constructor<>())
];
module(L)
[
class_<CAntirad,CGameObject>("CAntirad")
			.def(constructor<>())
];
module(L)
[
class_<CFoodItem,CGameObject>("CFoodItem")
			.def(constructor<>())
];
module(L)
[
class_<CBottleItem,CGameObject>("CBottleItem")
			.def(constructor<>())
];
module(L)
[
class_<CInventoryBox,CGameObject>("CInventoryBox")
			.def(constructor<>())
];
module(L)
[
class_<CExplosiveItem,CGameObject>("CExplosiveItem")
			.def(constructor<>())
];

}
