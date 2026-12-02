#include "../Application.h"
#include "Stage.h"

Stage::Stage(void)
{
}

Stage::~Stage(void)
{
}

void Stage::Init(void)
{
	modelId_ =MV1LoadModel("Data/Model/Stage/Stage.mv1");

	MV1SetScale(modelId_, DEFAULT_STAGE_SIZE);

	MV1SetPosition(modelId_, DEFAULT_STAGE_POS);

	// 衝突判定(モデルの全て)の前準備を行う
	MV1SetupCollInfo(modelId_, -1);
}

void Stage::Update(void)
{
}

void Stage::Draw(void)
{
	MV1DrawModel(modelId_);
}

void Stage::Release(void)
{
	MV1DeleteModel(modelId_);
}
