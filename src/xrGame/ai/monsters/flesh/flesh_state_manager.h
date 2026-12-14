#pragma once
#include "../monster_state_manager.h"

class CAI_Flesh;

class CStateManagerFlesh : public CMonsterStateManager<CAI_Flesh> {
	typedef CMonsterStateManager<CAI_Flesh> inherited;

public:

					CStateManagerFlesh	(CAI_Flesh *monster); 
	virtual void	execute				();
	virtual void	remove_links		(CObject* _object) { inherited::remove_links(_object);}
};
