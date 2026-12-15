////////////////////////////////////////////////////////////////////////////
//	Module 		: ef_storage_script.cpp
//	Created 	: 25.03.2002
//  Modified 	: 11.10.2002
//	Author		: Dmitriy Iassenev
//	Description : Evaluation functions storage class
////////////////////////////////////////////////////////////////////////////

#include "pch_script.h"
#include "ef_storage.h"
#include "ai_space.h"
#include "script_game_object.h"
#include "script_game_object_impl.h"
#include "entity_alive.h"
#include "script_engine.h"
#include "ef_base.h"
#include "xrServer_Objects_ALife.h"

using namespace luabind;

CEF_Storage *ef_storage()
{
	return	(&ai().ef_storage());
}

float evaluate(CEF_Storage *ef_storage, LPCSTR function, CScriptGameObject *_arg0, CScriptGameObject *_arg1, CScriptGameObject *_arg2, CScriptGameObject *_arg3)
{
	ef_storage->alife_evaluation(false);

	CBaseFunction	*f = ef_storage->function(function);
	if (!f) {
		ai().script_engine().script_log(eLuaMessageTypeError,"Cannot find evaluation function %s",function);
		return		(0.f);
	}

	ef_storage->non_alife().member()	= smart_cast<CEntityAlive*>(_arg0 ? &_arg0->object() : 0);
	if (_arg0 && !ef_storage->non_alife().member()) {
		ai().script_engine().script_log(eLuaMessageTypeError,"object %s is not herited from CSE_ALifeSchedulable!",*_arg0->cName());
		return		(0.f);
	}
	
	ef_storage->non_alife().enemy()	= smart_cast<CEntityAlive*>(_arg1 ? &_arg1->object() : 0);
	if (_arg1 && !ef_storage->non_alife().enemy()) {
		ai().script_engine().script_log(eLuaMessageTypeError,"object %s is not herited from CSE_ALifeSchedulable!",*_arg1->cName());
		return		(0.f);
	}

	ef_storage->non_alife().member_item()	= &_arg2->object();
	ef_storage->non_alife().enemy_item()	= &_arg3->object();

	return			(f->ffGetValue());
}

float evaluate(CEF_Storage *ef_storage, LPCSTR function, CScriptGameObject *_arg0, CScriptGameObject *_arg1, CScriptGameObject *_arg2)
{
	return			(evaluate(ef_storage,function,_arg0,_arg1,_arg2,0));
}

float evaluate(CEF_Storage *ef_storage, LPCSTR function, CScriptGameObject *_arg0, CScriptGameObject *_arg1)
{
	return			(evaluate(ef_storage,function,_arg0,_arg1,0,0));
}

float evaluate(CEF_Storage *ef_storage, LPCSTR function, CScriptGameObject *_arg0)
{
	return			(evaluate(ef_storage,function,_arg0,0,0,0));
}

float evaluate(CEF_Storage *ef_storage, LPCSTR function, CSE_ALifeObject *_arg0, CSE_ALifeObject *_arg1, CSE_ALifeObject *_arg2, CSE_ALifeObject *_arg3)
{
	ef_storage->alife_evaluation(true);

	CBaseFunction	*f = ef_storage->function(function);
	if (!f) {
		ai().script_engine().script_log(eLuaMessageTypeError,"Cannot find evaluation function %s",function);
		return		(0.f);
	}

	ef_storage->alife().member()	= smart_cast<CSE_ALifeSchedulable*>(_arg0);
	if (_arg0 && !ef_storage->alife().member()) {
		ai().script_engine().script_log(eLuaMessageTypeError,"object %s is not herited from CSE_ALifeSchedulable!",_arg1->name_replace());
		return		(0.f);
	}

	ef_storage->alife().enemy()	= smart_cast<CSE_ALifeSchedulable*>(_arg1);
	if (_arg1 && !ef_storage->alife().enemy()) {
		ai().script_engine().script_log(eLuaMessageTypeError,"object %s is not herited from CSE_ALifeSchedulable!",_arg1->name_replace());
		return		(0.f);
	}

	ef_storage->alife().member_item()	= _arg2;
	ef_storage->alife().enemy_item()	= _arg3;

	return			(f->ffGetValue());
}

float evaluate(CEF_Storage *ef_storage, LPCSTR function, CSE_ALifeObject *_arg0, CSE_ALifeObject *_arg1, CSE_ALifeObject *_arg2)
{
	return			(evaluate(ef_storage,function,_arg0,_arg1,_arg2,0));
}

float evaluate(CEF_Storage *ef_storage, LPCSTR function, CSE_ALifeObject *_arg0, CSE_ALifeObject *_arg1)
{
	return			(evaluate(ef_storage,function,_arg0,_arg1,0,0));
}

float evaluate(CEF_Storage *ef_storage, LPCSTR function, CSE_ALifeObject *_arg0)
{
	return			(evaluate(ef_storage,function,_arg0,0,0,0));
}

#pragma optimize("s",on)
void CEF_Storage::script_register(lua_State *L)
{
	module(L)
[
def("ef_storage",&ef_storage)
];
module(L)
[
class_<CEF_Storage>("cef_storage")
			.def("evaluate",	(float (*)(CEF_Storage*,LPCSTR,CScriptGameObject*))(&evaluate))
			.def("evaluate",	(float (*)(CEF_Storage*,LPCSTR,CScriptGameObject*,CScriptGameObject*))(&evaluate))
			.def("evaluate",	(float (*)(CEF_Storage*,LPCSTR,CScriptGameObject*,CScriptGameObject*,CScriptGameObject*))(&evaluate))
			.def("evaluate",	(float (*)(CEF_Storage*,LPCSTR,CScriptGameObject*,CScriptGameObject*,CScriptGameObject*,CScriptGameObject*))(&evaluate))
			.def("evaluate",	(float (*)(CEF_Storage*,LPCSTR,CSE_ALifeObject*))(&evaluate))
			.def("evaluate",	(float (*)(CEF_Storage*,LPCSTR,CSE_ALifeObject*,CSE_ALifeObject*))(&evaluate))
			.def("evaluate",	(float (*)(CEF_Storage*,LPCSTR,CSE_ALifeObject*,CSE_ALifeObject*,CSE_ALifeObject*))(&evaluate))
			.def("evaluate",	(float (*)(CEF_Storage*,LPCSTR,CSE_ALifeObject*,CSE_ALifeObject*,CSE_ALifeObject*,CSE_ALifeObject*))(&evaluate))
];

}