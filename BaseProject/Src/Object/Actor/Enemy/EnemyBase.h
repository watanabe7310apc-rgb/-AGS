#pragma once
#include <DxLib.h>
#include "../../../Utility/AsoUtility.h"
#include "../ActorBase.h"

class AnimationController;

class EnemyBase : public ActorBase 
{

public:

	//敵のデフォルトサイズ
	static constexpr VECTOR DEFAULT_SCALE = { 1.0f, 1.0f, 1.0f };

	//デフォルトの位置
	static constexpr VECTOR DEFAULT_POS = { 0.0f, 0.0f, 500.0f };

	//デフォルトの角度
	static constexpr VECTOR DEFAULT_ANGLE = { 0, 0, 0 };

	//デフォルトのローカル角度
	//static constexpr VECTOR DEFAULT_LOCAL_ANGLE = { 0.0f, AsoUtility::Deg2RadF(180.0f),  0.0f };

	// コンストラクタ
	EnemyBase(void);

	// デストラクタ
	virtual ~EnemyBase(void);

protected:

	virtual void InitLoad(void) = 0;

	virtual void InitTransform(void) = 0;

	virtual void InitAnimation(void) = 0;

	virtual void InitPost(void) = 0;

};
