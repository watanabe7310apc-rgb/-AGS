#include "EnemyHuman.h"
#include "../../../Application.h"
#include "./../../Common/AnimationController.h"

EnemyHuman::EnemyHuman(void)
{
}

EnemyHuman::~EnemyHuman(void)
{
}

void EnemyHuman::InitLoad(void)
{
	modelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Player/Player.mv1").c_str());
}

void EnemyHuman::InitTransform(void)
{
	scales_ = { 1.0f, 1.0f, 1.0f };

	angles_ = { 0.0f, 0.0f, 0.0f };

	localAngles_ = { 0.0f, AsoUtility::Deg2RadF(180.0f), 0.0f };

	pos_ = { 0.0f, 0.0f, 500.0f };

}

void EnemyHuman::InitAnimation(void)
{
	// 別のFBXファイルからアニメーションファイルを読み込み
	animationController_->Add(
		static_cast<int>(ANIM_TYPE::IDLE), 30.0f,
		(Application::PATH_MODEL + "Player/Idle.mv1").c_str());

	animationController_->Add(
		static_cast<int>(ANIM_TYPE::WALK), 30.0f,
		(Application::PATH_MODEL + "Player/Walk.mv1").c_str());

	// 初期アニメーション再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));

}

void EnemyHuman::InitPost(void)
{
}

