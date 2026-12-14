#pragma once

#include "../state.h"

template<typename _Object>
class	CStateMonsterPanic : public CState<_Object> {
	typedef CState<_Object>		inherited;
	typedef CState<_Object>*	state_ptr;
	
public:
						CStateMonsterPanic		(_Object *obj);
	virtual				~CStateMonsterPanic		();

	virtual void		initialize				();
	virtual	void		reselect_state			();
	virtual void		check_force_state		();
	virtual void		setup_substates			();
	virtual void		remove_links			(CObject* _object) { inherited::remove_links(_object);}
};

#include "monster_state_panic_inline.h"
