#pragma once
#include "EnemyBase.h"
class EnemyHuman : public EnemyBase
{
public:
	enum class ANIM_TYPE
	{
		IDLE,
		WALK,
		MAX
	};

	EnemyHuman(void);

	~EnemyHuman(void);

protected:

	void InitLoad(void) override;

	void InitTransform(void) override;

	void InitAnimation(void) override;

	void InitPost(void) override;
};

