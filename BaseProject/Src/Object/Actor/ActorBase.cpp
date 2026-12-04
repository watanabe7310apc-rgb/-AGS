#include "ActorBase.h"
#include "../../Utility/MatrixUtility.h"
#include "../Common/AnimationController.h"

ActorBase::ActorBase(void)
{
}

ActorBase::~ActorBase(void)
{
}

void ActorBase::Init(void)
{
	InitLoad();          // リソースロード
	InitTransform();     // Transform初期化
	InitTransformPost(); // 大きさ・回転・座標のモデル設定
	animationController_ = new AnimationController(modelId_);
	InitAnimation();     // アニメーションの初期化
	InitPost();          // 初期化後の個別処理
}

void ActorBase::Update(void)
{
	MATRIX mat = MatrixUtility::Multiplication(localAngles_, angles_);
	MV1SetRotationMatrix(modelId_, mat);
	animationController_->Update();
}

void ActorBase::Draw(void)
{
	MV1DrawModel(modelId_);
}

void ActorBase::Release(void)
{
	MV1DeleteModel(modelId_);
}


const VECTOR& ActorBase::GetPos(void) const
{
	return pos_;
}

void ActorBase::InitLoad(void)
{
}

void ActorBase::InitTransform(void)
{
}

void ActorBase::InitTransformPost(void)
{
	MV1SetScale(modelId_, scales_);
	MATRIX mat = MatrixUtility::Multiplication(localAngles_, angles_);
	MV1SetRotationMatrix(modelId_, mat);
	MV1SetPosition(modelId_, pos_);
}

void ActorBase::InitAnimation(void)
{
}

void ActorBase::InitPost(void)
{
}

void ActorBase::SetPos(const VECTOR& pos)
{
	pos_ = pos;
}
