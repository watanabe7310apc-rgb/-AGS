#include <DxLib.h>
#include "../Manager/SceneManager.h"
#include "../Manager/Camera.h"
#include "../Utility/AsoUtility.h"
#include "../Object/Grid.h"
#include "../Object/Actor/Enemy/EnemyBase.h"
#include "../Object/Actor/Player.h"
#include "../Object/Stage.h"
#include "../Object/Actor/Enemy/EnemyHuman.h"
#include "GameScene.h"

GameScene::GameScene(void)
{
}

GameScene::~GameScene(void)
{
}

void GameScene::Init(void)
{

	// グリッド線
	//grid_ = new Grid();
	//grid_->Init();

		// エネミー
	enemy_ = new EnemyHuman();
	enemy_->Init();


	// プレイヤー
	player_ = new Player();
	player_->Init();


	// ステージ
	stage_ = new Stage();
	stage_->Init();

	// カメラモードの変更
	Camera* camera = SceneManager::GetInstance().GetCamera();
	camera->SetFollow(player_);
	camera->ChangeMode(Camera::MODE::FOLLOW);
}

void GameScene::Update(void)
{

	// グリッド線
	//grid_->Update();

	// ステージ
	stage_->Update();

	// プレイヤー
	player_->Update();

	enemy_->Update();


	// 衝突判定
	Collision();

}

void GameScene::Draw(void)
{

	// ステージ
	stage_->Draw();

	// グリッド線
	//grid_->Draw();

	// プレイヤー
	player_->Draw();

	enemy_->Draw();

}

void GameScene::Release(void)
{

	// グリッド線
	grid_->Release();
	delete grid_;

	// プレイヤー
	player_->Release();
	delete player_;

	// ステージ
	stage_->Release();
	delete stage_;

	enemy_->Release();
	delete enemy_;

}

void GameScene::Collision(void)
{

	// ステージとプレイヤーの衝突
	CollisionStage();

}

void GameScene::CollisionStage(void)
{

	// ステージブロックとプレイヤーの衝突
	VECTOR playerPos = player_->GetPos();

	// 線分の上座標
	VECTOR topPos = playerPos;
	topPos.y = playerPos.y + (Player::COLLISION_LEN * 2.0f);
	lineTopPos_ = topPos;

	// 線分の下座標
	VECTOR downPos = playerPos;
	downPos.y = playerPos.y - Player::COLLISION_LEN;
	lineDownPos_ = downPos;

	// 線分とステージモデルの衝突判定
	MV1_COLL_RESULT_POLY result =
		MV1CollCheck_Line(stage_->GetModelId(), -1, topPos, downPos);
	if (result.HitFlag)
	{
	}
	// プレイヤーに衝突座標を渡す
	player_->CollisionStage(result.HitPosition);

}
